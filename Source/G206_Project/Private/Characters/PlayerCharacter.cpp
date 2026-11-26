// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues


#include "Characters/PlayerCharacter.h"

#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"

#include "Items/Item.h"
#include "Components/InteractableComponent.h"
#include "Components/HealthComponent.h"

#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

#include "Animation/AnimMontage.h"

#include "Engine/Engine.h"
#include "DrawDebugHelpers.h"
#include "Components/CapsuleComponent.h"

#include "Net/UnrealNetwork.h"

#include "Game/GameModeG206.h"

APlayerCharacter::APlayerCharacter()
{
	
	PrimaryActorTick.bCanEverTick = true;
	
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
	
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 400.f, 0.0f);
	
	SpringArm = CreateDefaultSubobject<USpringArmComponent>("SA");
	SpringArm->SetupAttachment(GetRootComponent());
	SpringArm->TargetArmLength = 300.0f;
	SpringArm->bUsePawnControlRotation = true;
	
	Camera = CreateDefaultSubobject<UCameraComponent>("CAM");
	Camera->SetupAttachment(SpringArm);
	
	InteractableComponent = CreateDefaultSubobject<UInteractableComponent>("IC");
	
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Block); //interactable channel
}

void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (IsLocallyControlled()) //only on your machine
	{
		UpdateHover();
	}
}


void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	InteractableComponent->OnHoldCompleted.AddDynamic(this, &APlayerCharacter::HandleHoldCompleted);
}

void APlayerCharacter::UpdateHover()
{
	//pick up / interact code
	const FVector Start = Camera->GetComponentLocation();
	const FVector End = Start + Camera->GetForwardVector() * TraceLength;

	FCollisionQueryParams IgnoreList;
	IgnoreList.AddIgnoredActor(this); //player... will eventually be interactable...

	FHitResult SphereHit;
	GetWorld()->SweepSingleByChannel(
		SphereHit,
		Start,
		End,
		FQuat::Identity,
		ECC_GameTraceChannel1, //interactable channel
		FCollisionShape::MakeSphere(TraceSphereRadius),
		IgnoreList);

	AActor* HitActor = SphereHit.GetActor();
	
	if (IsValid(HitActor))
	{
		float DistanceBetweenPlayerAndInteractable = FVector::Dist(SphereHit.GetActor()->GetActorLocation(), GetActorLocation());
		if (DistanceBetweenPlayerAndInteractable > InteractRange)
		{
			HitActor = nullptr; //dont glow it's too far away
		} 
	}
	
	if (HoveredActor.IsStale()) //the hover has been dleted
	{
		HoveredActor = nullptr;
		UpdateInteractPrompt("");
	}

	if (HitActor == HoveredActor){ return; } //hovering over the same thing

	FString Prompt = "";
	
	if (HoveredActor.IsValid())
	{
		if (UInteractableComponent* OldHover = HoveredActor->FindComponentByClass<UInteractableComponent>())
		{
			OldHover->HideOutline(); //at this point we know we're not hovering over our old hoveredActor
		}
	}

	if (IsValid(HitActor))
	{
			if (UInteractableComponent* NewHover = HitActor->FindComponentByClass<UInteractableComponent>())
        	{
        		NewHover->ShowOutline(); // new actor! make it glow
				Prompt = NewHover->GetPromptText();
        	}
	}

    
	HoveredActor = HitActor;
	UpdateInteractPrompt(Prompt);
	
}

void APlayerCharacter::HandleHoldCompleted(AActor* Interactor)
{
	
	HealthComponent->Revive();
	
}

void APlayerCharacter::HandleLifeStateChanged(ELifeState NewLifeState)
{
	Super::HandleLifeStateChanged(NewLifeState);
	InteractableComponent->SetActive(NewLifeState == ELifeState::Downed);
	UpdateRotationMode();
	
	if (NewLifeState == ELifeState::Dead)
	{
		if (AGameModeG206* GameMode = GetWorld()->GetAuthGameMode<AGameModeG206>())
		{
			GameMode->CheckForReset();
		}
	}
	
}

void APlayerCharacter::NotifyControllerChanged()
{
	//was on begin play before... but guidelines saying to put it here instead
	Super::NotifyControllerChanged();
	
	if (APlayerController* PlayerController = Cast<APlayerController>(GetController())) {

		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer())) {

			Subsystem->AddMappingContext(MappingContext, 0);

		}

	}
}

void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(MovementAction, ETriggerEvent::Triggered, this, &APlayerCharacter::Input_Move);
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &APlayerCharacter::Input_Look);
		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Triggered, this, &APlayerCharacter::Input_Interact);
		EnhancedInputComponent->BindAction(InteractHoldAction, ETriggerEvent::Triggered, this, &APlayerCharacter::Input_InteractHold);
		EnhancedInputComponent->BindAction(AttackAction, ETriggerEvent::Started, this, &APlayerCharacter::Input_UseItem);
		EnhancedInputComponent->BindAction(DropItemAction, ETriggerEvent::Started, this, &APlayerCharacter::Input_DropItem);

		//FOR JUMP... lets just use the regular Character.cpp jump for now
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &APlayerCharacter::Input_Jump); //just call the regular Character.cpp jump
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

	}
}

//===INPUT===
void APlayerCharacter::Input_Move(const FInputActionValue& val)
{
	if (GetLifeState() == ELifeState::Dead) {return;}

	const FVector2D MoveAxisVal = val.Get<FVector2D>();

	const FRotator ControlRotation = GetControlRotation();
	const FRotator YawRotation(0.0f, ControlRotation.Yaw, 0.0f);
	
	
	const FVector Forward = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	AddMovementInput(Forward, MoveAxisVal.Y);

	const FVector Right = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
	AddMovementInput(Right, MoveAxisVal.X);
	
}
void APlayerCharacter::Input_Look(const FInputActionValue& val)
{
	const FVector2D LookAxisValue = val.Get<FVector2D>();

	AddControllerYawInput(LookAxisValue.X);
	AddControllerPitchInput(LookAxisValue.Y);
}
void APlayerCharacter::Input_Jump()
{
	if (GetLifeState() == ELifeState::Dead || GetLifeState() == ELifeState::Downed) {return;}
	Super::Jump();
}
void APlayerCharacter::Input_Interact()
{
	if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Cyan, "Interact pressed");} 
	if (GetLifeState() == ELifeState::Dead || GetLifeState() == ELifeState::Downed) { return; }
	if(InteractWithActorInView()) {return;}
	//if there's nothing to pick up, either
	//do nothing, stow, or equip
	Server_StowOrEquipItem();
}
void APlayerCharacter::Input_InteractHold()
{
	if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Yellow, "hold pulse... hovering: " + GetNameSafe(HoveredActor.Get()));}
	
	if (GetLifeState() == ELifeState::Dead || GetLifeState() == ELifeState::Downed) {return;}
	if (HoveredActor.IsValid())
	{
		Server_HoldInteract(HoveredActor.Get());
	}
}
void APlayerCharacter::Input_UseItem()
{

	if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Cyan, "Attack pressed");}
	if (GetLifeState() == ELifeState::Dead || GetLifeState() == ELifeState::Downed)
	{
		if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, "error: you are dead OR downed... cannot attack");} 
		return;
	}
	
	Server_UseItem();
	
}
void APlayerCharacter::Input_DropItem()
{
	Server_DropItem();	
}
//======

//===ITEMS===
void APlayerCharacter::DropMainHandItem()
{
	if( !IsValid(MainHandItem))
	{
		if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, "error: main hand item is not valid");} 
		return;
	}
	MainHandItem->DropItem();
	MainHandItem = nullptr;
}
void APlayerCharacter::DropOffHandItem()
{

	if( !IsValid(OffHandItem))
	{
		if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, "error: off hand item is not valid");} 
		return;
	}
	OffHandItem->DropItem();
	OffHandItem = nullptr;
}

void APlayerCharacter::UpdateRotationMode()
{
	//if im holding a gun AND im not currently downed/dead -> Third person style shooter character movement
	bool shouldFaceCamera = GetHoldType() == EHoldType::Ranged && GetLifeState() != ELifeState::Downed && GetLifeState() != ELifeState::Dead;
	
	if (shouldFaceCamera)
	{
		
		GetCharacterMovement()->bOrientRotationToMovement = false;
		GetCharacterMovement()->bUseControllerDesiredRotation = true;
		
	} else
	{
		GetCharacterMovement()->bOrientRotationToMovement = true;
		GetCharacterMovement()->bUseControllerDesiredRotation = false;
		
	}
}

void APlayerCharacter::PickUpItem(AItem* Item)
{

	if(!IsValid(Item) || Item->CanBePickedUp() == false)
	{
		if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, "error: item is not valid OR cannot be picked up");} 
		return;
	}
	
	if (IsValid(MainHandItem))
	{
		//Main hand is full... 
		if (!IsValid(OffHandItem))
		{
			StowOrEquipItem();
		}else
		{
			//main hand will always hold the item we picked up last
			DropMainHandItem();
		}
	}
	
	//now there is guarentd space in the main hand
	MainHandItem = Item;
	Item->Equip(GetMesh());
}

EHoldType APlayerCharacter::GetHoldType() const
{
	if (!IsValid(MainHandItem))
	{
		return EHoldType::Default;
	}
	return MainHandItem->GetHoldType();
}

void APlayerCharacter::StowOrEquipItem()
{

	AItem* ItemToEquip = OffHandItem;
	AItem* ItemToStow = MainHandItem;
	
	if (IsValid(ItemToStow))
	{
		ItemToStow->Stow(GetMesh());
	}
	if (IsValid(ItemToEquip))
	{
		ItemToEquip->Equip(GetMesh());
	}
	
	OffHandItem = ItemToStow;
	MainHandItem = ItemToEquip;
	
}
void APlayerCharacter::DropItem()
{
	
	if (IsValid(MainHandItem))
	{
		DropMainHandItem();
	}else if (IsValid(OffHandItem))
	{
		DropOffHandItem();
	}
}
//======

//===INTERACT===
bool APlayerCharacter::InteractWithActorInView()
{
	//pick up / interact code
	const FVector Start = Camera->GetComponentLocation();
	const FVector End = Start + Camera->GetForwardVector() * TraceLength;

	FCollisionQueryParams IgnoreList;
	IgnoreList.AddIgnoredActor(this);

	FHitResult SphereHit;
	GetWorld()->SweepSingleByChannel(
		SphereHit,
		Start,
		End,
		FQuat::Identity,
		ECC_GameTraceChannel1, //interactable channel
		FCollisionShape::MakeSphere(TraceSphereRadius),
		IgnoreList);

	if (!IsValid(SphereHit.GetActor())) {return false;}
	
	float DistanceBetweenPlayerAndInteractable = FVector::Dist(SphereHit.GetActor()->GetActorLocation(), GetActorLocation());
	if (DistanceBetweenPlayerAndInteractable > InteractRange)
	{
		if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Green, "line trace got an interactable hit, but was too far away");} 
		return false;
	}
	
	DrawDebugLine(GetWorld(), Start, SphereHit.Location, FColor::Green, false, 5.f);
	DrawDebugSphere(GetWorld(), SphereHit.Location, TraceSphereRadius, 8, FColor::Green, false, 5.f);
	if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Green, "we hit an interactable actor");} 
	
	//i cant think of a way to not cast to item here.....................
	if (AItem* Item = Cast<AItem>(SphereHit.GetActor()))
	{
		//PickUpItem(Item);
		Server_PickUpItem(Item);
		return true;
	}	

	
	return false;
	
}
//======

//===REPLICATION
void APlayerCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ThisClass, MainHandItem);
	DOREPLIFETIME(ThisClass, OffHandItem);

}

void APlayerCharacter::OnRep_MainHandItem()
{
	UpdateRotationMode();
}



void APlayerCharacter::Server_PickUpItem_Implementation(AItem* Item)
{
	//the server has to double check no funny business is happening
	if (GetLifeState() == ELifeState::Dead)
	{
		if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Green, "client is dead and tried picking up item");} 
		return;
	}
	if (!IsValid(Item))
	{
		if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Green, "the item client tried picking up item but was not valid");} 
		return;
	}
	if (FVector::Dist(Item->GetActorLocation(), GetActorLocation()) > InteractRange)
	{
		if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Green, "client tried picking up item but was too far away");} 
		return;
	}
	if (ActionState == EActionState::Busy) { return; }
	if (!Item->CanBePickedUp()) { return; }
	
	//absolutely nothing funny from this point on:
	//youre free to pick up
	PickUpItem(Item);
	UpdateRotationMode();
	
	if (GrabMontage)
	{
		Multicast_PlayMontage(GrabMontage, FName("Default"));
	}
	
}
void APlayerCharacter::Server_StowOrEquipItem_Implementation()
{
	if (GetLifeState() == ELifeState::Dead)
	{
		if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Green, "client is dead and tried stowing/equipping");} 
		return;
	}
	
	if (ActionState == EActionState::Busy) { return; }
	if (!IsValid(MainHandItem) && !IsValid(OffHandItem))
	{
		MainHandItem = nullptr;
		OffHandItem = nullptr;
		return;
	}
	
	StowOrEquipItem();
	UpdateRotationMode();
	
	if (SwapStowEquipMontage)
	{
		Multicast_PlayMontage(SwapStowEquipMontage, FName("Default"));
	}
	
}
void APlayerCharacter::Server_DropItem_Implementation()
{
	if (GetLifeState() == ELifeState::Dead)
	{
		if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Green, "client is dead and tried dropping an item");} 
		return;
	}
	if (ActionState == EActionState::Busy) { return; }
	if (!IsValid(MainHandItem) && !IsValid(OffHandItem))
	{
		MainHandItem = nullptr;
		OffHandItem = nullptr;
		return;
	}
	
	DropItem();
	UpdateRotationMode();
	
	if (DropMontage)
	{
		Multicast_PlayMontage(DropMontage, FName("Default"));
	}
}
void APlayerCharacter::Server_UseItem_Implementation()
{
	if (ActionState == EActionState::Busy) { return; }
	
	if (GetLifeState() == ELifeState::Dead || GetLifeState() == ELifeState::Downed)
	{
		if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, "client is dead OR downed and tried usingan item");} 
		return;
	}
	
	if (!IsValid(MainHandItem))
	{
		MainHandItem = nullptr;
		return;
	}
	
	if (!MainHandItem->UseItem()) { return; }
	
	if (UAnimMontage* Montage = MainHandItem->GetUseMontage())
	{
		int TotalMontageSections = Montage->GetNumSections();
		int RandomSectionIndex = FMath::RandRange(0, TotalMontageSections - 1);
		Multicast_PlayMontage(Montage, Montage->GetSectionName(RandomSectionIndex));
		
	} else {
		if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Green, "no use anim montage for main hand item");} 
	}
	
	//WE HAVE TO CHECK IF ITS VALID ONCE MORE BECAUSE IF IT WAS CONSUMED OR THROWN WE GOTTA CLEAR THE ITEM POINTER
	if (!IsValid(MainHandItem) || MainHandItem->GetOwner() != this)
	{
		MainHandItem = nullptr;
		UpdateRotationMode();
	}
	
}
void APlayerCharacter::Server_HoldInteract_Implementation(AActor* Target)
{
	//me holding interact on something else
	if (!IsValid(Target) || Target == this) { return; }
	
	if (GetLifeState() == ELifeState::Dead || GetLifeState() == ELifeState::Downed)
	{
		if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, "client is dead OR downed and tried usingan item");} 
		return;
	}
	
	if (ActionState == EActionState::Busy) { return; }
	
	if (FVector::Dist(Target->GetActorLocation(), GetActorLocation()) > InteractRange) { return; }
	
	if (UInteractableComponent* PotentialInteractableActor = Target->FindComponentByClass<UInteractableComponent>())
	{
		if (PotentialInteractableActor->AddHoldCharge(this) && InteractHoldMontage)//hold interact takes the player peforming the action
		{
			Multicast_PlayMontage(InteractHoldMontage, FName("Default"));
		}
	}
	
}
void APlayerCharacter::Multicast_PlayMontage_Implementation(UAnimMontage* Montage, FName SectionName)
{
	
	if (!IsValid(Montage)) { return ; }

	PlayAnimMontage(Montage, 1.f, SectionName);
	
}

//===UI===
void APlayerCharacter::Client_ShowRoomChoicesUI_Implementation(const TArray<TSubclassOf<ARoom>>& Choices, EDoorDir Dir)
{
	ShowRoomChoicesUI(Choices, Dir);
}

void APlayerCharacter::Server_PickRoom_Implementation(int32 Index)
{
	OnRoomPicked.Broadcast(Index); //the grid listening
}

void APlayerCharacter::Client_ShowRetryUI_Implementation()
{
	ShowRetryUI();
}
void APlayerCharacter::Server_Retry_Implementation()
{
	if (AGameModeG206* GameMode = GetWorld()->GetAuthGameMode<AGameModeG206>())
	{
		GameMode->RetryRun();
	}
}
//======

