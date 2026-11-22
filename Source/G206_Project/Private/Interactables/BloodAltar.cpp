// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues

#include "Interactables/BloodAltar.h"

#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/InteractableComponent.h"
#include "Components/HealthComponent.h"

#include "Components/PointLightComponent.h"
#include "Engine/CollisionProfile.h"
#include "Kismet/GameplayStatics.h"

#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"

#include "Game/GameStateG206.h"

// Sets default values
ABloodAltar::ABloodAltar()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	CollisionBox = CreateDefaultSubobject<UBoxComponent>("CB");
	SetRootComponent(CollisionBox);
	CollisionBox->SetCollisionProfileName(UCollisionProfile::BlockAllDynamic_ProfileName);
	CollisionBox->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
	CollisionBox->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Block); 
	
	AltarMesh = CreateDefaultSubobject<UStaticMeshComponent>("AM");
	AltarMesh->SetupAttachment(GetRootComponent());
	AltarMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
	AltarParticles = CreateDefaultSubobject<UNiagaraComponent>("AP");
	AltarParticles->SetupAttachment(GetRootComponent());
	
	AltarLight = CreateDefaultSubobject<UPointLightComponent>("AL");
	AltarLight->SetupAttachment(GetRootComponent());
	
	InteractableComponent = CreateDefaultSubobject<UInteractableComponent>("IC");
	
	bReplicates = true;
	
}

// Called when the game starts or when spawned
void ABloodAltar::BeginPlay()
{
	Super::BeginPlay();
	
	InteractableComponent->OnHoldCompleted.AddDynamic(this, &ABloodAltar::HandleHoldCompleted);

}

void ABloodAltar::HandleHoldCompleted(AActor* Interactor)
{
	
	UHealthComponent* Health = Interactor->FindComponentByClass<UHealthComponent>();
	
	if (!Health) { return; }
	
	float Damage = -1 * (Health->GetHealth() * SacrificePercent);
	
	if (!Health->ChangeHealth(Damage)) { return; } //if health did not change then do NOT add moonlight
	
	GetWorld()->GetGameState<AGameStateG206>()->ChangeDaylight(1); //add 1 daylight
	
	Multicast_PlayUseEffects();
	
}


void ABloodAltar::Multicast_PlayUseEffects_Implementation()
{
	if (UseSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, UseSound, GetActorLocation());
	}
	
	if (UseEffect)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), UseEffect, GetActorLocation());
	}
	
	//not replicated so throw em here in mult
	AltarParticles->Deactivate(); 
	AltarLight->SetVisibility(false);
	InteractableComponent->SetActive(false);
	
}
