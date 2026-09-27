// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues

#include "Components/HealthComponent.h"
#include "Engine/Engine.h"

// Sets default values for this component's properties
UHealthComponent::UHealthComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}


// Called when the game starts
void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();

	Health = MaxHealth;
	
}

// Called every frame
void UHealthComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UHealthComponent::ReceiveDamage(float Amount)
{
	if (Amount <= 0)
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Orange,
			"Apply Damage failed... Damage amount was ZERO or NEGATIVE");
		}
		return;
	} // Return if Amount is 0 or negatie
	if (!IsAlive())
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Orange,
			GetOwner()->GetName() + " is not alive... cannot take damage");
		}
		return;
	} // Return if Actor is dead
	
	Health = FMath::Clamp(Health - Amount, 0.f, MaxHealth);
	
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red,
		GetOwner()->GetName() + " took " + FString::SanitizeFloat(Amount) + " damage||Current Health:" + FString::SanitizeFloat(Health));
	} // print string whats going on
	
}

void UHealthComponent::Heal(float Amount)
{
	if (Amount <= 0)
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Orange,
			"Heal failed... Heal amount was ZERO or NEGATIVE");
		}
		return;
	} // return heal is 0 or negative
	if (!IsAlive())
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Orange,
			GetOwner()->GetName() + " is not alive... cannot be healed");
		}
		return;
	} // return if dead
	if (Health >= MaxHealth)
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Orange,
			GetOwner()->GetName() + " is already at full health");
		}
		return;
	} // return if full

	Health = FMath::Clamp(Health + Amount, 0.f, MaxHealth);

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Green,
		GetOwner()->GetName() + " healed " + FString::SanitizeFloat(Amount) + "||Current Health: " + FString::SanitizeFloat(Health));
	} // print string
}

bool UHealthComponent::IsAlive()
{
	return Health > 0.f;
}

