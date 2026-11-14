// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues

#include "Components/HealthComponent.h"
#include "Engine/Engine.h"
#include "Net/UnrealNetwork.h"
#include "TimerManager.h"


// Sets default values for this component's properties
UHealthComponent::UHealthComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

// Called when the game starts
void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();

	if (GetOwner()->HasAuthority()) { Health = MaxHealth; }
	
}


// Called every frame
void UHealthComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UHealthComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ThisClass, Health);
	DOREPLIFETIME(ThisClass, LifeState);
}

bool UHealthComponent::ChangeHealth(float Amount)
{
	
	if (GetOwner()->HasAuthority() == false) { return false; } //clients cannot use this function
	
	if (FMath::IsNearlyZero(Amount))
	{
		if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Orange,
		"ChangeHealth failed... Amount was ZERO");
		return false; // is zero
	}
	if (!CanChangeHealth())
	{
		if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Orange,
		GetOwner()->GetName() + " is not alive... cannot change health");
		return false; //dead
	}
	if (Amount > 0.f && Health >= MaxHealth)
	{
		if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Orange,
		GetOwner()->GetName() + " is already at full health");
		return false;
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
	
	OnHealthChanged.Broadcast(this, OldHealth, Health);
	UpdateLifeState();
	return true;
}

bool UHealthComponent::CanChangeHealth()
{
	return LifeState != ELifeState::Dead && LifeState != ELifeState::Downed;
}

void UHealthComponent::UpdateLifeState()
{
	
	if (GetOwner()->HasAuthority() == false) { return; } //clients cannot use this function
	
	if (LifeState == ELifeState::Dead) { return; } //dying is final. no changing lifestate once you're dead
	
	
	ELifeState NewLifeState;
	if (Health <= 0.f){
		if (DeathTimerWentOff)
		{
			NewLifeState = ELifeState::Dead;
		}else
		{
			NewLifeState = ELifeState::Downed;
		}
	}
	else if (Health < MaxHealth * 0.5f) {
		NewLifeState = ELifeState::Injured;
	}
	else {
		NewLifeState = ELifeState::Healthy;
	}
	
	
	if (NewLifeState == LifeState) { return; } // nothing changed dont call the delegate }
	
	
	if (NewLifeState == ELifeState::Downed) //downed starts bleed out timer
	{
		StartDeathTimer();
	}else
	{
		ClearDeathTimer();
	}
	//update life state
	//might change but for now, if you're below 50% health, you're injured
	//above 50% youre healthy, and at 0, you're downed
	LifeState = NewLifeState;
	OnLifeStateChanged.Broadcast(LifeState);
	
}

void UHealthComponent::Revive()
{
	if (!GetOwner()->HasAuthority()) { return; } //revive runs on server
	if (LifeState != ELifeState::Downed) { return; } 
	
	float OldHealth = Health;
	Health = MaxHealth / 3;
	OnHealthChanged.Broadcast(this, OldHealth, Health);
	
	UpdateLifeState();
	
}


//===REPLICATIONNN===
void UHealthComponent::OnRep_Health(float OldHealth)
{
	//the OldHealth variable SHOULD be auto filled by unreal with "Healths" old value
	OnHealthChanged.Broadcast(this, OldHealth, Health);

}

void UHealthComponent::OnRep_LifeState()
{
	OnLifeStateChanged.Broadcast(LifeState);

}
//======

//===DEATH TIMER STUFF===
void UHealthComponent::StartDeathTimer()
{
	GetWorld()->GetTimerManager().SetTimer(DeathTimer, this, &UHealthComponent::OnDeathTimerFinished, DeathTimerCount, false);
	
	if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Orange,
GetOwner()->GetName() + "'s death timer STARTED");
}

void UHealthComponent::ClearDeathTimer()
{
	GetWorld()->GetTimerManager().ClearTimer(DeathTimer);
	
	if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Green,
GetOwner()->GetName() + "'s death timer has been cleared");
}

void UHealthComponent::OnDeathTimerFinished()
{
	DeathTimerWentOff = true; 
	UpdateLifeState();
	
	if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red,
GetOwner()->GetName() + "'s death timer has finished... they are now dead");
}
//====