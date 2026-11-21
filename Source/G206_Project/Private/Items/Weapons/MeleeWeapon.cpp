// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues


#include "Items/Weapons/MeleeWeapon.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"
#include "Engine/Engine.h"

AMeleeWeapon::AMeleeWeapon()
{

	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	TraceStart = CreateDefaultSubobject<USceneComponent>("TS");
	TraceStart->SetupAttachment(GetRootComponent());

	TraceEnd = CreateDefaultSubobject<USceneComponent>("TE");
	TraceEnd->SetupAttachment(GetRootComponent());

}

void AMeleeWeapon::Tick(float DeltaTime)
{

	Super::Tick(DeltaTime);
	SweepTimer += DeltaTime;

	if (SweepTimer >= MaxSweepTime) {
		EndSweeping();
		if (GEngine) { GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, "The sweep timer triggered!!!"); }
		return; //you've swept for too long... you prob missed your anim notify!
	}

	FVector Start = TraceStart->GetComponentLocation();
	FVector End = TraceEnd->GetComponentLocation();

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	Params.AddIgnoredActor(GetOwner());

	//everyone we already hit this swing is inside of ignore actors
	//update the params
	for (TWeakObjectPtr<AActor>& Actor : IgnoreActors)
	{
		if (Actor.IsValid()) {
			Params.AddIgnoredActor(Actor.Get());
		}
	}

	PerformSphereSweep(Start, End, Params);
	//TODO if we start noticing the sweeps are missing, add another sweep from tip to tip
}

void AMeleeWeapon::PerformSphereSweep(FVector& StartingPos, FVector& EndingPos, FCollisionQueryParams& Params) //params ref
{
	FHitResult Hit;

	bool bHit = GetWorld()->SweepSingleByChannel(Hit, StartingPos, EndingPos, FQuat::Identity, ECC_GameTraceChannel2, FCollisionShape::MakeSphere(TraceSphereRadius), Params); //game trace channel 2 = MeleeAble

	DrawDebugLine(GetWorld(), StartingPos, EndingPos, bHit ? FColor::Red : FColor::Green, false, 1.f);

	DrawDebugSphere(GetWorld(), StartingPos, TraceSphereRadius, 8, bHit ? FColor::Red : FColor::Green, false, 1.f);
	DrawDebugSphere(GetWorld(), EndingPos, TraceSphereRadius, 8, bHit ? FColor::Red : FColor::Green, false, 1.f);

	if (!bHit || !IsValid(Hit.GetActor())) { return; }

	IgnoreActors.Add(Hit.GetActor());
	Params.AddIgnoredActor(Hit.GetActor());

	DealDamageTo(Hit.GetActor());

}

void AMeleeWeapon::StartSweeping()
{
	
	if (UseSound) { UGameplayStatics::PlaySoundAtLocation(this, UseSound, GetActorLocation()); }
	
	if (!HasAuthority()) { return; }
	IgnoreActors.Empty();
	SweepTimer = 0.0f;

	SetActorTickEnabled(true);
}

void AMeleeWeapon::EndSweeping()
{
	IgnoreActors.Empty();
	SweepTimer = 0.0f;
	SetActorTickEnabled(false);

}

