// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues

#pragma once

#include "CoreMinimal.h"
#include "Items/Item.h"
#include "Consumable.generated.h"


class USoundBase;
class UNiagaraSystem;
/**
 * 
 */
UCLASS()
class G206_PROJECT_API AConsumable : public AItem
{
	GENERATED_BODY()
	
private:
	
	UPROPERTY(EditDefaultsOnly, Category = Consumable)
	TObjectPtr<USoundBase> UseSound;
	
	UPROPERTY(EditDefaultsOnly, Category = Consumable)
	TObjectPtr<UNiagaraSystem> UseEffect;
	
	UPROPERTY(EditDefaultsOnly, Category = Consumable)
	float HealAmount = 0.f;
	
	UPROPERTY(EditDefaultsOnly, Category = Consumable)
	int AmmoAmount = 0;
	
	UPROPERTY(EditDefaultsOnly, Category = Consumable)
	float SpeedMultiplier = 0.0f; //just for speed
	
	UPROPERTY(EditDefaultsOnly, Category = Consumable)
	float SpeedDuration = 0.0f; //just for speed
	
	UPROPERTY(EditDefaultsOnly, Category = Consumable)
	float DaylightAmount = 0.0f; //just for speed
	
	UPROPERTY(EditDefaultsOnly, Category = Consumable)
	int MaxUses = 1;
	
	UPROPERTY(VisibleDefaultsOnly, Category = Consumable)
	int UsesRemaining = 1;
	
	UFUNCTION(NetMulticast, Reliable)
	void Multicast_PlayUseEffects();

public:
	
	virtual void BeginPlay() override;
	
	bool UseItem() override;
	
};
