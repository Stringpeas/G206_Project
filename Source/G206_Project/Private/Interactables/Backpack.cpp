// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues


#include "Interactables/Backpack.h"
#include "Engine/Engine.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Components/InteractableComponent.h"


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
	bNetUseOwnerRelevancy = true;
	
}

// Called when the game starts or when spawned
void ABackpack::BeginPlay()
{
	Super::BeginPlay();
	
}

void ABackpack::OpenBackpack()
{
	if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Green, "open backpack function...");} 
	
}


void ABackpack::HandleHoldCompleted(AActor* Interactor)
{
	OpenBackpack();
	if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Green, "HOLD COMPLETE ON BAKCPACK");} 

}
