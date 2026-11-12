// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues


#include "Interactables/Backpack.h"

#include "Engine/Engine.h"
#include "Engine/CollisionProfile.h"

#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Components/InteractableComponent.h"

#include "Items/Item.h"
#include "Net/UnrealNetwork.h"


// Sets default values
ABackpack::ABackpack()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	CollisionBox = CreateDefaultSubobject<UBoxComponent>("CB");
	SetRootComponent(CollisionBox);
	CollisionBox->SetCollisionProfileName(UCollisionProfile::PhysicsActor_ProfileName);
	CollisionBox->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
	CollisionBox->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Block);//new channel "Interactable"
	CollisionBox->SetSimulatePhysics(true);
	
	BackpackMesh = CreateDefaultSubobject<UStaticMeshComponent>("BPM");
	BackpackMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	BackpackMesh->SetupAttachment(GetRootComponent());
	
	InteractableComponent = CreateDefaultSubobject<UInteractableComponent>("IC");
	
	bReplicates = true;
	SetReplicatingMovement(true);
	
}

void ABackpack::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ThisClass, CurrentCharge);
}

// Called when the game starts or when spawned
void ABackpack::BeginPlay()
{
	Super::BeginPlay();
	
	InteractableComponent->OnHoldCompleted.AddDynamic(this, &ABackpack::HandleHoldCompleted);
	InteractableComponent->OnHoldCharged.AddDynamic(this, &ABackpack::HandleHoldCharged);

}

void ABackpack::OpenBackpack()
{
	if (!HasAuthority()) { return; }
	
	if (CurrentCharge >= MaxCharge)
	{
		if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Green, "backpack cannot be opened again, charge > max");} 
		return;
	}
	
	if (AvailableItems.Num() <= 0)
	{
		if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Green, "backpack has noavail items");} 
		return;
	}
	
	int i = FMath::RandRange(0, AvailableItems.Num() - 1);
	TSubclassOf<AItem> RandomItem = AvailableItems[i];
	
	AItem* SpawnedItem = GetWorld()->SpawnActor<AItem>(RandomItem, GetActorLocation() + FVector(0,0,50), GetActorRotation());
	
	if (!IsValid(SpawnedItem)) { return; }
	
	float ImpulsePower = FMath::RandRange(MinImpulsePower, MaxImpulsePower);
	const FVector PopDirection = FMath::VRandCone(FVector::UpVector, FMath::DegreesToRadians(20.f));
	SpawnedItem->GetCollisionBox()->AddImpulse(ImpulsePower * PopDirection, NAME_None, true);	//ignore mass
	
	CurrentCharge++;
	
	if (CurrentCharge >= MaxCharge)
	{
		ApplyEmptyLook();
		SetLifeSpan(5.f);
	}
	
}

void ABackpack::HandleHoldCompleted(AActor* Interactor)
{
	//handle hold completed is run on the serer
	OpenBackpack();
	if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Green, "HOLD COMPLETE ON BAKCPACK");} 

}

void ABackpack::HandleHoldCharged(AActor* Interactor)
{
	JiggleBackpack();
}

void ABackpack::OnRep_CurrentCharge()
{
	
	if (CurrentCharge >= MaxCharge)
	{
		ApplyEmptyLook();
	}
	
}

void ABackpack::ApplyEmptyLook() //applies empty look... and handles other stuff 
{
	if (IsValid(OpenedMesh))
	{
		BackpackMesh->SetStaticMesh(OpenedMesh);
	}
	
	InteractableComponent->SetActive(false);
	CollisionBox->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
	
	return;
}


void ABackpack::JiggleBackpack()
{
	
	CollisionBox->AddImpulse(FVector(0.f, 0.f, 150.f), NAME_None, true);
	CollisionBox->AddAngularImpulseInDegrees(FMath::VRand() * 180.f, NAME_None, true);
	
}
