// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues


#include "Items/Item.h"
#include "Characters/BaseCharacter.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Engine/CollisionProfile.h"



AItem::AItem()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false; //dont need rn
	
	
	CollisionBox = CreateDefaultSubobject<UBoxComponent>("CB");
	SetRootComponent(CollisionBox);
	CollisionBox->SetCollisionProfileName(UCollisionProfile::PhysicsActor_ProfileName);
	CollisionBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	CollisionBox->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
	CollisionBox->SetSimulatePhysics(true);
	
	ItemMesh = CreateDefaultSubobject<UStaticMeshComponent>("IM");
	ItemMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	ItemMesh->SetupAttachment(GetRootComponent());
	
}

void AItem::BeginPlay()
{
	Super::BeginPlay();
	
}

void AItem::Equip(ABaseCharacter* NewOwner, FName HandSocket)
{
	
	if ( !IsValid(NewOwner) || ItemState == EItemState::CurrentlyHeld ){ return; }
	
	SetOwner(NewOwner);
	SetItemWorldPhysics(false);
	
	AttachItemToSocket(HandSocket); //when equipping it goes to hand
	
	ItemState = EItemState::CurrentlyHeld;
	
}

void AItem::Stow(FName StowSocket)
{
	//you can only stow specific items... so if the item is not in the hand or cannot be stowed, return
	if (ItemState != EItemState::CurrentlyHeld || !CanBeStowed()){ return; }
	
	AttachItemToSocket(StowSocket);
	ItemState = EItemState::CurrentlyStowed;
}

void AItem::DropItem()
{
	if (ItemState == EItemState::CurrentlyOnFloor) { return; }
	
	FDetachmentTransformRules TransformRules(EDetachmentRule::KeepWorld, true);
	DetachFromActor(TransformRules);
	
	SetOwner(nullptr);
	SetItemWorldPhysics(true);
	ItemState = EItemState::CurrentlyOnFloor;
	
}

void AItem::UseItem(ABaseCharacter* Char)
{
	//NADA
}

void AItem::SetItemWorldPhysics(bool bEnabled)
{
	
	if ( bEnabled )
	{
		CollisionBox->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
		CollisionBox->SetSimulatePhysics(true);
	}
	else
	{
		CollisionBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		CollisionBox->SetSimulatePhysics(false);
	}
	
}

void AItem::AttachItemToSocket(FName SocketName)
{
	if (const ACharacter* CharacterToAttach = Cast<ACharacter>(GetOwner()))
	{
		
		FAttachmentTransformRules TransformRules(EAttachmentRule::SnapToTarget, true);
		AttachToComponent(CharacterToAttach->GetMesh(), TransformRules, SocketName);
		
	}
}

