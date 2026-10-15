// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues

#pragma once

#include "CoreMinimal.h"
#include "Items/Weapons/Weapon.h"
#include "RangedWeapon.generated.h"

/**
 * 
 */
UCLASS()
class G206_PROJECT_API ARangedWeapon : public AWeapon
{
	GENERATED_BODY()
	
private:
	
	TArray<TWeakObjectPtr<AActor>> IgnoreActors; //something that dies in one hit mid swing... weak pointer destroys itself when actor goes null

	UPROPERTY(EditDefaultsOnly, Category = Weapon)
	float TraceSphereRadius = 10.0f;
	
	UPROPERTY(EditDefaultsOnly, Category = Weapon)
	float TraceRange = 3000.0f;
	
protected:
	
public:
	
	void BeginPlay() override;
	void UseItem() override;
	
	bool GetAimVector(FVector& OutAimVector);
	void PerformLineTrace(FVector& StartingPos, FVector& EndingPos); //... its still a sphere sweep... the bullet is a lil thickah
	
};
