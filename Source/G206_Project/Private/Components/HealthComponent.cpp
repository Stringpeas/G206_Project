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

void UHealthComponent::ChangeHealth(float Amount, AActor* Instigator)
{
	if (FMath::IsNearlyZero(Amount))
	{
		if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Orange,
		"ChangeHealth failed... Amount was ZERO");
		return; // is zero
	}
	if (!IsAlive())
	{
		if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Orange,
		GetOwner()->GetName() + " is not alive... cannot change health");
		return; //dead
	}
	if (Amount > 0.f && Health >= MaxHealth)
	{
		if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Orange,
		GetOwner()->GetName() + " is already at full health");
		return;
	}

	const float OldHealth = Health;
	Health = FMath::Clamp(Health + Amount, 0.f, MaxHealth);

	if (Amount < 0.f) //DAMAGE DEALT
	{
		if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red,
		GetOwner()->GetName() + " took " + FString::SanitizeFloat(-Amount) + " damage||Current Health:" + FString::SanitizeFloat(Health));
	}
	else //WAS HEALED!
	{
		if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Green,
		GetOwner()->GetName() + " healed " + FString::SanitizeFloat(Amount) + "|| Current Health: " + FString::SanitizeFloat(Health));
	}

	OnHealthChanged.Broadcast(this, OldHealth, Health, Instigator);
	UpdateLifeState();
}

bool UHealthComponent::IsAlive()
{
	return Health > 0.f;
}

void UHealthComponent::UpdateLifeState()
{
	ELifeState NewLifeState;

	if (Health <= 0.f){
		NewLifeState = ELifeState::Downed;
	}
	else if (Health < MaxHealth * 0.5f) {
		NewLifeState = ELifeState::Injured;
	}
	else {
		NewLifeState = ELifeState::Healthy;
	}
	
	if (NewLifeState == LifeState)
	{
		return; //dont call the delegate
	}
	
	//update life state
	//might change but for now, if you're below 50% health, you're injured
	//above 50% youre healthy, and at 0, you're downed
	LifeState = NewLifeState;
	OnLifeStateChanged.Broadcast(LifeState);
	
}