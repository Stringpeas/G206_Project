// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues

#pragma once

#include "CoreMinimal.h"
#include "Items/Weapons/Weapon.h"
#include "MeleeWeapon.generated.h"

class UBoxComponent;
class USoundBase;
/**
 * 
 */
UCLASS()
class G206_PROJECT_API AMeleeWeapon : public AWeapon
{
	GENERATED_BODY()

private:

	//UPROPERTY(EditDefaultsOnly, Category = Weapon)
	//TObjectPtr<UBoxComponent> HitBox;

	UPROPERTY(EditDefaultsOnly, Category = Weapon)
	TObjectPtr<USceneComponent> TraceStart;

	UPROPERTY(EditDefaultsOnly, Category = Weapon)
	TObjectPtr<USceneComponent> TraceEnd;


	TArray<TWeakObjectPtr<AActor>> IgnoreActors; //something that dies in one hit mid swing... weak pointer destroys itself when actor goes null

	
	UPROPERTY(EditDefaultsOnly, Category = Consumable)
	TObjectPtr<USoundBase> UseSound;
	
	
	float SweepTimer = 0.0f; //trying to use tick here... scared of an anim notify missing
	float MaxSweepTime = 2.0f;

	UPROPERTY(EditDefaultsOnly, Category = Weapon)
	float TraceSphereRadius = 25.0f;

public:

	AMeleeWeapon();

	virtual void Tick(float DeltaTime) override;

	void PerformSphereSweep(FVector& StartingPos, FVector& EndingPos, FCollisionQueryParams& Params);

	void StartSweeping();
	void EndSweeping();

};
