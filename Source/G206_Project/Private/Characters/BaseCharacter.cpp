// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues


#include "Characters/BaseCharacter.h"
#include "Components/HealthComponent.h"

// Sets default values
ABaseCharacter::ABaseCharacter()
{
	PrimaryActorTick.bCanEverTick = false;
	HealthComponent = CreateDefaultSubobject<UHealthComponent>("HC");

}

void ABaseCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

void ABaseCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

ELifeState ABaseCharacter::GetLifeState() const
{
	return HealthComponent->GetLifeState();
}
