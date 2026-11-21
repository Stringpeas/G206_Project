// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues


#include "Interactables/Fireplace.h"

#include "Engine/Engine.h"
#include "Engine/CollisionProfile.h"

#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/InteractableComponent.h"
#include "NiagaraComponent.h"

#include "Characters/PlayerCharacter.h"

#include "Game/GameStateG206.h"

// Sets default values
AFireplace::AFireplace()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	CollisionBox = CreateDefaultSubobject<UBoxComponent>("CB");
	SetRootComponent(CollisionBox);
	CollisionBox->SetCollisionProfileName(UCollisionProfile::BlockAllDynamic_ProfileName);
	CollisionBox->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
	CollisionBox->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Block);//new channel "Interactable"
	CollisionBox->SetSimulatePhysics(false);
	
	FireplaceMesh = CreateDefaultSubobject<UStaticMeshComponent>("FM");
	FireplaceMesh->SetupAttachment(GetRootComponent());
	FireplaceMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
	FireParticles = CreateDefaultSubobject<UNiagaraComponent>("FP");
	FireParticles->SetupAttachment(GetRootComponent());
	
	InteractableComponent = CreateDefaultSubobject<UInteractableComponent>("IC");
	
	bReplicates = true;
	//no need to replicate movement like backpack
}

// Called when the game starts or when spawned
void AFireplace::BeginPlay()
{
	Super::BeginPlay();
	InteractableComponent->OnHoldCompleted.AddDynamic(this, &AFireplace::HandleHoldCompleted);
}

void AFireplace::HandleHoldCompleted(AActor* Interactor)
{
	APlayerCharacter* Player = Cast<APlayerCharacter>(Interactor);
	
	if (!IsValid(Player)) { return; }
	
	if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Orange, "HOLD COMPLETE ON FIRE");} 
	
	//if players are currently escaping and they interact with the fire... they've won!
	AGameStateG206* GameState = GetWorld()->GetGameState<AGameStateG206>();
	if (GameState->bEscaping)
	{
		GameState->Multicast_Win();
		return;
	}
	
	Player->Client_ShowRetryUI();
	
}

// Called every frame
