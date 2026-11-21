// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues

#pragma once

#include "CoreMinimal.h"
#include "Items/Weapons/Weapon.h"
#include "RangedWeapon.generated.h"

class USoundBase;
/**
 * 
 */
UCLASS()
class G206_PROJECT_API ARangedWeapon : public AWeapon
{
	GENERATED_BODY()
	
private:
	
	TArray<TWeakObjectPtr<AActor>> IgnoreActors; //something that dies in one hit mid swing... weak pointer destroys itself when actor goes null

	UPROPERTY(EditDefaultsOnly, Category = Traces)
	float TraceSphereRadius = 10.0f;
	
	UPROPERTY(EditDefaultsOnly, Category = Traces)
	float TraceRange = 3000.0f;
	
	UPROPERTY(EditDefaultsOnly, Category = Ammo)
	int MaxAmmo = 15;
	
	UPROPERTY(VisibleDefaultsOnly, Replicated, Category = Ammo)
	int Ammo = 15;
	
	//SFX
	UPROPERTY(EditDefaultsOnly, Category = Consumable)
	TObjectPtr<USoundBase> UseSound;
	UFUNCTION(Client, Unreliable)
	void Client_PlayUseSound();
	
protected:
	
public:
	
	void BeginPlay() override;
	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
	bool UseItem() override;
	
	
	bool RestoreAmmo(int Amount);
	
	bool GetAimVector(FVector& OutStart, FVector& OutAimVector);
	void PerformLineTrace(FVector& StartingPos, FVector& EndingPos); //... its still a sphere sweep... the bullet is a lil thickah
	
};
