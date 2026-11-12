// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues


#include "Forest/Door.h"

#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Components/InteractableComponent.h"

// Sets default values
ADoor::ADoor()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
    
	Root = CreateDefaultSubobject<USceneComponent>("R");
	SetRootComponent(Root);
    
	TallGrass = CreateDefaultSubobject<UStaticMeshComponent>("TG");
	TallGrass->SetupAttachment(GetRootComponent());
	TallGrass->SetCollisionEnabled(ECollisionEnabled::NoCollision); //the box does the blocking
    
	CollisionBox = CreateDefaultSubobject<UBoxComponent>("CB");
	CollisionBox->SetupAttachment(GetRootComponent());
	CollisionBox->SetCollisionProfileName("BlockAll");
	CollisionBox->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
	CollisionBox->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Block); //interactable channel
    
	InteractableComponent = CreateDefaultSubobject<UInteractableComponent>("IC");
	
	bReplicates = true;

}

// Called when the game starts or when spawned
void ADoor::BeginPlay()
{
	Super::BeginPlay();
	
	if (!HasAuthority()) { return; }
	InteractableComponent->OnHoldCompleted.AddDynamic(this, &ADoor::HandleHoldCompleted);
}


void ADoor::HandleHoldCompleted(AActor* Interactor)
{
	OnDoorHeld.Broadcast(DoorRow, DoorCol, Dir, Interactor, RoomChoices);
}

