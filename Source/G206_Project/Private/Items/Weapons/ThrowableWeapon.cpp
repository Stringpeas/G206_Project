// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues

#include "Items/Weapons/ThrowableWeapon.h"
#include "Components/BoxComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"
#include "GameFramework/ProjectileMovementComponent.h"


AThrowableWeapon::AThrowableWeapon()
{
	
	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>("PM");
	ProjectileMovement->SetActive(false);
	ProjectileMovement->SetAutoActivate(false);
	
}

bool AThrowableWeapon::UseItem()
{
	//
	FVector ThrowVector;
	
	if (GetThrowDirection(ThrowVector))
	{
		AActor* Thrower = GetOwner();
		
		DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
		
		SetOwner(nullptr);
		
		
		GetCollisionBox()->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		
		GetCollisionBox()->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
		
		GetCollisionBox()->IgnoreActorWhenMoving(Thrower, true);
		
		GetCollisionBox()->OnComponentHit.AddDynamic(this, &ThisClass::OnThrownHit);
		
		ProjectileMovement->Velocity = ThrowVector * ThrowSpeed;
		
		ProjectileMovement->SetActive(true);
		ProjectileMovement->Activate();
		
		
		
		return true;
	}
	
	return false;
}

bool AThrowableWeapon::GetThrowDirection(FVector& OutThrowVector)
{
	if (!IsValid(GetOwner())) { return false; }
	
	if (APawn* Holder = Cast<APawn>(GetOwner()))
	{
		
		AController* Controller = Holder->GetController();
		if (!Controller) { return false; }
		
		FVector ViewLocation;
		FRotator ViewRotation;
		
		Controller->GetPlayerViewPoint(ViewLocation, ViewRotation); //changed by ref
		FVector AimVector = ViewLocation + ViewRotation.Vector() * 3000;
		
		
		OutThrowVector = (AimVector - GetActorLocation()).GetSafeNormal();
		OutThrowVector.Z += ThrowTilt;
		
		OutThrowVector.Normalize();
		
		return true;
		
		
	}else {
		
		return false;
		
	}
}

void AThrowableWeapon::Multicast_PlayHitEffect_Implementation(FVector_NetQuantize Location)
{
	if (!IsValid(HitEffect)) { return; }
	
	UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), HitEffect, Location);
	
}


void AThrowableWeapon::OnThrownHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	DealDamageTo(OtherActor);
	Multicast_PlayHitEffect(Hit.ImpactPoint);

	SetActorHiddenInGame(true);
	SetActorEnableCollision(false);
	SetLifeSpan(0.2f);
}

