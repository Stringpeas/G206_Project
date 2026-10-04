// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues


#include "Items/Item.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Components/SceneComponent.h"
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
	CollisionBox->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Block);//new channel "Interactable"
	CollisionBox->SetSimulatePhysics(true);
	
	ItemMesh = CreateDefaultSubobject<UStaticMeshComponent>("IM");
	ItemMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	ItemMesh->SetupAttachment(GetRootComponent());
	
}

void AItem::BeginPlay()
{
	Super::BeginPlay();
	
}

void AItem::Equip(USceneComponent* HolderMesh)
{
	
	if ( !IsValid(HolderMesh) || ItemState == EItemState::CurrentlyHeld ){ return; }
	
    SetOwner(HolderMesh->GetOwner());
	SetItemWorldPhysics(false);
	
	AttachItemToSocket(HolderMesh, MainHandSocketName); //when equipping it goes to hand
	
	ItemState = EItemState::CurrentlyHeld;
	
}

void AItem::Stow(USceneComponent* HolderMesh)
{
	//
	if (!IsValid(HolderMesh) || ItemState != EItemState::CurrentlyHeld) { return; }
	
    AttachItemToSocket(HolderMesh, OffHandSocketName);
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

void AItem::UseItem()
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

void AItem::AttachItemToSocket(USceneComponent* HolderMesh, FName SocketName)
{
	if (!IsValid(HolderMesh)) { return; }

	FAttachmentTransformRules TransformRules(EAttachmentRule::SnapToTarget, true);
	GetRootComponent()->AttachToComponent(HolderMesh, TransformRules, SocketName);
}

