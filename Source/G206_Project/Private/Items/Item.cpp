// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues


#include "Items/Item.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Components/SceneComponent.h"
#include "Components/InteractableComponent.h"
#include "Engine/CollisionProfile.h"
#include "Net/UnrealNetwork.h"
#include "Components/PointLightComponent.h"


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
	
	InteractableComponent = CreateDefaultSubobject<UInteractableComponent>("IC");
	
	ItemLight = CreateDefaultSubobject<UPointLightComponent>("IL");
	ItemLight->SetupAttachment(ItemMesh);
	ItemLight->SetMobility(EComponentMobility::Movable);
	ItemLight->SetCastShadows(false);
	ItemLight->SetAttenuationRadius(250.f);
	ItemLight->SetIntensity(500.f);
	
	CollisionBox->SetCanEverAffectNavigation(false);
	ItemMesh->SetCanEverAffectNavigation(false);
	
	bReplicates = true;
	SetReplicatingMovement(true);
	bNetUseOwnerRelevancy = true;
	
}

void AItem::BeginPlay()
{
	Super::BeginPlay();
	
}

void AItem::Equip(USceneComponent* HolderMesh)
{
	//
	if (!HasAuthority()){ return; }
	if ( !IsValid(HolderMesh) || ItemState == EItemState::CurrentlyHeld ){ return; }
	
    SetOwner(HolderMesh->GetOwner());
	//SetItemWorldPhysics(false);
	
	SetItemStateOnServer(EItemState::CurrentlyHeld);

	AttachItemToSocket(HolderMesh, MainHandSocketName); //when equipping it goes to hand
	
	//ItemState = EItemState::CurrentlyHeld;
	
}

void AItem::Stow(USceneComponent* HolderMesh)
{
	//
	if (!HasAuthority()){ return; }
	if (!IsValid(HolderMesh) || ItemState != EItemState::CurrentlyHeld) { return; }
	
    AttachItemToSocket(HolderMesh, OffHandSocketName);
	
	//ItemState = EItemState::CurrentlyStowed;
	SetItemStateOnServer(EItemState::CurrentlyStowed);
}

void AItem::DropItem()
{
	if (!HasAuthority()){ return; }
	if (ItemState == EItemState::CurrentlyOnFloor) { return; }
	
	FDetachmentTransformRules TransformRules(EDetachmentRule::KeepWorld, true);
	DetachFromActor(TransformRules);
	
	SetOwner(nullptr);
	//SetItemWorldPhysics(true);
	
	//ItemState = EItemState::CurrentlyOnFloor;
	SetItemStateOnServer(EItemState::CurrentlyOnFloor);
	
}

bool AItem::UseItem()
{
	return true;
	//NADA
}


void AItem::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const

{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ThisClass, ItemState);
}

void AItem::SetItemWorldPhysics(bool bEnabled)
{
	
	if ( bEnabled )
	{
		CollisionBox->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
		CollisionBox->SetSimulatePhysics(true);
		ItemLight->SetVisibility(true);
	}
	else
	{
		CollisionBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		CollisionBox->SetSimulatePhysics(false);
		ItemLight->SetVisibility(false);
	}
	
}

void AItem::AttachItemToSocket(USceneComponent* HolderMesh, FName SocketName)
{
	if (!IsValid(HolderMesh)) { return; }

	FAttachmentTransformRules TransformRules(EAttachmentRule::SnapToTarget, true);
	GetRootComponent()->AttachToComponent(HolderMesh, TransformRules, SocketName);
}

//===REPLICATE===
void AItem::SetItemStateOnServer(EItemState NewItemState)
{
	ItemState = NewItemState;
	SetItemWorldPhysics(ItemState == EItemState::CurrentlyOnFloor);
	ForceNetUpdate();
}

void AItem::OnRep_ItemState() //this NEVER runs on the server
{
	SetItemWorldPhysics(ItemState == EItemState::CurrentlyOnFloor);
	if (ItemState != EItemState::CurrentlyOnFloor)
	{
		OnRep_AttachmentReplication(); //called when server attachement changes
	}
}
//======
