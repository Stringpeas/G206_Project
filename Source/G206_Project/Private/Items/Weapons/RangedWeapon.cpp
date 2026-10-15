// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues


#include "Items/Weapons/RangedWeapon.h"
#include "DrawDebugHelpers.h"


void ARangedWeapon::BeginPlay()
{
	Super::BeginPlay();
	
}

void ARangedWeapon::UseItem()
{
	Super::UseItem();
	
	FVector StartingPos = GetActorLocation();
	FVector EndingPos;
	
	if (GetAimVector(EndingPos))
	{
		PerformLineTrace(StartingPos, EndingPos);
	}
	
}

bool ARangedWeapon::GetAimVector(FVector& OutAimVector)
{
	if (!IsValid(GetOwner())) { return false; }
	
	if (APawn* Holder = Cast<APawn>(GetOwner()))
	{
		
		AController* Controller = Holder->GetController();
		if (!Controller) { return false; }
		
		FVector ViewLocation;
		FRotator ViewRotation;
		
		Controller->GetPlayerViewPoint(ViewLocation, ViewRotation); //changed by ref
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
	
	bool bHit = GetWorld()->SweepSingleByChannel(Hit, StartingPos, EndingPos, FQuat::Identity, ECC_Visibility, FCollisionShape::MakeSphere(TraceSphereRadius), Params); //game trace channel 2 = MeleeAble

	DrawDebugLine(GetWorld(), StartingPos, EndingPos, bHit ? FColor::Red : FColor::Green, false, 1.f);
	
	if (!bHit || !IsValid(Hit.GetActor())) { return; }

	DrawDebugPoint(GetWorld(), Hit.ImpactPoint, 5.f, FColor::Blue, false, 3.f);

	DealDamageTo(Hit.GetActor());
	
}
