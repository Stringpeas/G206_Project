// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues


#include "Characters/BaseCharacter.h"
#include "Components/HealthComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "TimerManager.h"
#include "Net/UnrealNetwork.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"

// Sets default values
ABaseCharacter::ABaseCharacter()
{
	PrimaryActorTick.bCanEverTick = false;
	HealthComponent = CreateDefaultSubobject<UHealthComponent>("HC");
	GetMesh()->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones; //keeps bones moving offscreen
}

void ABaseCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	DefaultSpeed = GetCharacterMovement()->MaxWalkSpeed;
	DefaultRotationRate = GetCharacterMovement()->RotationRate;
	
	HealthComponent->OnLifeStateChanged.AddDynamic(this, &ABaseCharacter::HandleLifeStateChanged);
	HandleLifeStateChanged(GetLifeState()); //run once for starting state
	
	HealthComponent->OnHealthChanged.AddDynamic(this, &ABaseCharacter::HandleHealthChanged);
	
}

void ABaseCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ThisClass, DefaultSpeedMultiplier);
}



void ABaseCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

ELifeState ABaseCharacter::GetLifeState() const
{
	return HealthComponent->GetLifeState();
}

void ABaseCharacter::HandleLifeStateChanged(ELifeState NewLifeState)
{
	//Our material has a Bloody parameter! when our life state changes to injured lets swap to the bloody texture
	//will not crash if a child of BaseCharacter does not have a material with bloody parameter
	if (NewLifeState == ELifeState::Healthy)
	{
		GetMesh()->SetScalarParameterValueOnMaterials("Bloody", 0.f);
	}else
	{
		GetMesh()->SetScalarParameterValueOnMaterials("Bloody", 1.f);
	}
	ApplyMovementChanges();
}

void ABaseCharacter::HandleHealthChanged(UHealthComponent* HealthComp, float OldValue, float NewValue)
{
	if (NewValue >= OldValue) { return; } //healed or revived, no blood
	if (!IsValid(TakeDamageEffect)) { return; }

	UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), TakeDamageEffect, GetActorLocation());
}

void ABaseCharacter::OnRep_DefaultSpeedMultiplier()
{
	ApplyMovementChanges();
}



void ABaseCharacter::SetActionState(EActionState NewState)
{
	ActionState = NewState;
	ApplyMovementChanges();
}

void ABaseCharacter::SetDefaultWalkSpeed(float NewSpeed)
{
	DefaultSpeed = NewSpeed;
	ApplyMovementChanges();
}

void ABaseCharacter::ApplyMovementChanges()
{
	float NewSpeed = DefaultSpeed * DefaultSpeedMultiplier;
	FRotator NewRotationRate = DefaultRotationRate;
	
	if (ActionState == EActionState::Busy)
	{
		NewSpeed = NewSpeed / BusySpeedDivider;
		NewRotationRate = NewRotationRate * (1.f / BusyRotationDivider); //no divide on rotator????
	}
	
	if (GetLifeState() == ELifeState::Injured) {
		
		NewSpeed = NewSpeed / InjuredSpeedDivider;
		
	}
	
	if (GetLifeState() == ELifeState::Downed) {
		
		NewSpeed = NewSpeed / DownedSpeedDivider;
		NewRotationRate = NewRotationRate * (1.f / BusyRotationDivider);

	}
	
	GetCharacterMovement()->MaxWalkSpeed = NewSpeed;
	GetCharacterMovement()->RotationRate = NewRotationRate;
	
}

bool ABaseCharacter::ApplySpeedBuff(float Multiplier, float Duration)
{
	if (!HasAuthority()) { return false; }
	if (Duration <= 0.f) { return false; }
	
	DefaultSpeedMultiplier = Multiplier; //replicates and the onrep applies it
	
	
	ApplyMovementChanges();
	
	GetWorldTimerManager().SetTimer(SpeedMultiplierTimer, this, &ThisClass::EndSpeedBuff, Duration, false);
	
	return true;
}

void ABaseCharacter::EndSpeedBuff()
{
	DefaultSpeedMultiplier = 1.f;
	ApplyMovementChanges();
}
