// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues


#include "Items/Consumables/Consumable.h"

#include "Components/HealthComponent.h"
#include "Engine/Engine.h"

//upset that i have to do this but... im too lazy to redesign at this point
#include "Characters/PlayerCharacter.h"
#include "Items/Weapons/RangedWeapon.h"
#include "Game/GameStateG206.h"

//sfx vfx
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"

void AConsumable::BeginPlay()
{
	Super::BeginPlay();
	if (HasAuthority()){UsesRemaining = MaxUses;}
	
}

bool AConsumable::UseItem()
{
	
	bool bConsumedCharge = false; //only true if effect acc did something/should be consumed
	
	APlayerCharacter* Player = Cast<APlayerCharacter>(GetOwner());
	
	if (!IsValid(Player)) { return false; }
	
	//HealAmount,AmmoAmount,SpeedMultiplier,SpeedDuration
	if (HealAmount > 0)
	{
		if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Cyan, "CONSUMABLE HEAL");} 
		if (UHealthComponent* PlayerHealthComponent = Player->GetHealthComponent())
		{
			if (PlayerHealthComponent->ChangeHealth(HealAmount)) {bConsumedCharge = true;}
		}
		
	}
	
	if (AmmoAmount > 0)
	{
		if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Cyan, "CONSUMABLE AMMO");} 
		if (ARangedWeapon* RangedWeapon = Cast<ARangedWeapon>(Player->GetOffHandItem())) //ammo goes into the gun in the OFF hand
		{
			if (RangedWeapon->RestoreAmmo(AmmoAmount)) {bConsumedCharge = true;}
		}
	}
	
	if (SpeedMultiplier > 0 && SpeedDuration > 0)
	{
		if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Cyan, "CONSUMABLE SPEED");}
		if (Player->ApplySpeedBuff(SpeedMultiplier, SpeedDuration)) {bConsumedCharge = true;}
		
	}
	
	if (DaylightAmount > 0)
	{
		if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Cyan, "CONSUMABLE DAYLIGHT");}
		if (AGameStateG206* GameState = GetWorld()->GetGameState<AGameStateG206>())
		{
			if (GameState->ChangeDaylight(DaylightAmount)) {bConsumedCharge = true;}
		}
	}
	
	if (!bConsumedCharge) { return false; } //if we didnt consume... return false... nothing happened!
	
	Multicast_PlayUseEffects();
	
	UsesRemaining--;
	
	if (UsesRemaining <= 0)
	{
		Destroy();
	}
	
	return true;
	
}

void AConsumable::Multicast_PlayUseEffects_Implementation()
{
	if (UseSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, UseSound, GetActorLocation());
	}
	
	if (UseEffect)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), UseEffect, GetActorLocation());
	}
	
}


