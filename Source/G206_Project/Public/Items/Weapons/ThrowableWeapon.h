// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues

#pragma once

#include "CoreMinimal.h"
#include "Items/Weapons/Weapon.h"
#include "ThrowableWeapon.generated.h"

/**
 * 
 */

class UProjectileMovementComponent;
class UNiagaraSystem;

UCLASS()
class G206_PROJECT_API AThrowableWeapon : public AWeapon
{
	GENERATED_BODY()
	
private:
	
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UProjectileMovementComponent> ProjectileMovement;
	
	UPROPERTY(EditDefaultsOnly, Category = Throwable)
	float ThrowSpeed = 1000.f;
	
	UPROPERTY(EditDefaultsOnly, Category = Throwable)
	float ThrowTilt = 0.2f;

	UPROPERTY(EditDefaultsOnly, Category = Throwable)
	TObjectPtr<UNiagaraSystem> HitEffect;
	
public:
	
	AThrowableWeapon();
	
	bool UseItem() override;

	bool GetThrowDirection(FVector& OutThrowVector); //ref
	
	UFUNCTION()
	void OnThrownHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);
	
	UFUNCTION(NetMulticast, Reliable)
	void Multicast_PlayHitEffect(FVector_NetQuantize Location);
};
