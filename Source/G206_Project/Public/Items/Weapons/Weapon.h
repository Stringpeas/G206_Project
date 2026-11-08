// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues

#pragma once

#include "CoreMinimal.h"
#include "Items/Item.h"
#include "Weapon.generated.h"

/**
 * 
 */
UCLASS()
class G206_PROJECT_API AWeapon : public AItem
{
	GENERATED_BODY()

private:
	
	UPROPERTY(EditDefaultsOnly, Category = Weapon)
	float Damage = 10.f;

protected:
	
	void DealDamageTo(AActor* HitActor);
	
public:
	
	//===GETTER SETTER===
	FORCEINLINE float GetDamage() const { return Damage; }
	//======
};
