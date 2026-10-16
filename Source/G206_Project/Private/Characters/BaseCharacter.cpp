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
	
	HealthComponent->OnLifeStateChanged.AddDynamic(this, &ABaseCharacter::HandleLifeStateChanged);
	HandleLifeStateChanged(GetLifeState());
	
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

