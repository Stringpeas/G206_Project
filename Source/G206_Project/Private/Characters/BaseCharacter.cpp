// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues


#include "Characters/BaseCharacter.h"
#include "Components/HealthComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

// Sets default values
ABaseCharacter::ABaseCharacter()
{
	PrimaryActorTick.bCanEverTick = false;
	HealthComponent = CreateDefaultSubobject<UHealthComponent>("HC");

}


void ABaseCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	DefaultSpeed = GetCharacterMovement()->MaxWalkSpeed;
	DefaultRotationRate = GetCharacterMovement()->RotationRate;
	
}

void ABaseCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

ELifeState ABaseCharacter::GetLifeState() const
{
	return HealthComponent->GetLifeState();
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
	if (ActionState == EActionState::Busy)
	{
		GetCharacterMovement()->MaxWalkSpeed = DefaultSpeed / BusySpeedDivider;
		GetCharacterMovement()->RotationRate = DefaultRotationRate * (1.f / BusyRotationDivider);
	}else
	{
		GetCharacterMovement()->MaxWalkSpeed = DefaultSpeed;
		GetCharacterMovement()->RotationRate = DefaultRotationRate;
	}
}

