// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues


#include "Interactables/EndLantern.h"

#include "Engine/Engine.h"
#include "Engine/CollisionProfile.h"

#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/InteractableComponent.h"
#include "NiagaraComponent.h"

#include "Components/PointLightComponent.h"

// Sets default values
AEndLantern::AEndLantern()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true; //to spin
	
	CollisionBox = CreateDefaultSubobject<UBoxComponent>("CB");
	SetRootComponent(CollisionBox);
	CollisionBox->SetCollisionProfileName(UCollisionProfile::BlockAllDynamic_ProfileName);
	CollisionBox->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
	CollisionBox->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Block); 
	
	LanternMesh = CreateDefaultSubobject<UStaticMeshComponent>("LM");
	LanternMesh->SetupAttachment(GetRootComponent());
	LanternMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
	LanternParticles = CreateDefaultSubobject<UNiagaraComponent>("LP");
	LanternParticles->SetupAttachment(GetRootComponent());
	
	LanternLight = CreateDefaultSubobject<UPointLightComponent>("LL");
	LanternLight->SetupAttachment(GetRootComponent());
	
	InteractableComponent = CreateDefaultSubobject<UInteractableComponent>("IC");
	
	bReplicates = true;
	
}

// Called when the game starts or when spawned
void AEndLantern::BeginPlay()
{
	Super::BeginPlay();
	
	InteractableComponent->OnHoldCompleted.AddDynamic(this, &AEndLantern::HandleHoldCompleted);
	
}

void AEndLantern::HandleHoldCompleted(AActor* Interactor)
{
	
	OnLanternHeld.Broadcast(GetActorLocation());
	
}

void AEndLantern::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	LanternMesh->AddLocalRotation(FRotator(0.f, 45 * DeltaTime, 0.f));
}


