// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues


#include "Items/Weapons/RangedWeapon.h"
#include "DrawDebugHelpers.h"
#include "Net/UnrealNetwork.h"
#include "Kismet/GameplayStatics.h"


void ARangedWeapon::BeginPlay()
{
	Super::BeginPlay();
	if (HasAuthority()){Ammo = MaxAmmo; }
	
}

void ARangedWeapon::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ThisClass, Ammo);
}

bool ARangedWeapon::UseItem()
{
	//Super::UseItem();
	
	if (Ammo <= 0) { return false; }
	
	Ammo--;
	
	Client_PlayUseSound();
	
	FVector StartingPos;
	FVector EndingPos;
	
	if (GetAimVector(StartingPos, EndingPos))
	{
		PerformLineTrace(StartingPos, EndingPos);
	}
	
	return true;
}

bool ARangedWeapon::RestoreAmmo(int Amount)
{
	
	if (!HasAuthority()) { return false; }
	
	if (Amount <= 0 || Ammo >= MaxAmmo) { return false; } //nothing happened... for the dont consume charge part

	Ammo = FMath::Clamp(Ammo + Amount, 0, MaxAmmo);
	
	return true;
	
}

bool ARangedWeapon::GetAimVector(FVector& OutStart, FVector& OutAimVector)
{
	if (!IsValid(GetOwner())) { return false; }
	
	if (APawn* Holder = Cast<APawn>(GetOwner()))
	{
		
		AController* Controller = Holder->GetController();
		if (!Controller) { return false; }
		
		FVector ViewLocation;
		FRotator ViewRotation;
		
		Controller->GetPlayerViewPoint(ViewLocation, ViewRotation); //changed by ref
		
		OutStart = ViewLocation;
		OutAimVector = ViewLocation + ViewRotation.Vector() * TraceRange;
		
		return true;
		
		
	}else {
		
		return false;
		
	}
	
}

void ARangedWeapon::PerformLineTrace(FVector& StartingPos, FVector& EndingPos)
{
	
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	Params.AddIgnoredActor(GetOwner());

	FHitResult Hit;
	
	//TODO figure out how to make it so that they dont get hit through walls? check if i can trace along two channels
	
	bool bHit = GetWorld()->SweepSingleByChannel(Hit, StartingPos, EndingPos, FQuat::Identity, ECC_Visibility, FCollisionShape::MakeSphere(TraceSphereRadius), Params);

	DrawDebugLine(GetWorld(), StartingPos, EndingPos, bHit ? FColor::Red : FColor::Green, false, 1.f);
	
	if (!bHit || !IsValid(Hit.GetActor())) { return; }

	DrawDebugPoint(GetWorld(), Hit.ImpactPoint, 5.f, FColor::Blue, false, 3.f);

	DealDamageTo(Hit.GetActor());
	
}

void ARangedWeapon::Client_PlayUseSound_Implementation()
{
	if (UseSound)
	{
		UGameplayStatics::PlaySound2D(this, UseSound);
	}
}
