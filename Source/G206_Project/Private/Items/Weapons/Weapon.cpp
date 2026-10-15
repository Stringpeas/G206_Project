// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues


#include "Items/Weapons/Weapon.h"
#include "Components/HealthComponent.h"



void AWeapon::DealDamageTo(AActor* HitActor)
{
	//if (!HasAuthority()) { return; }
	if (!IsValid(HitActor) || HitActor == GetOwner() ){return;}
	
	if (UHealthComponent* HealthComponent = HitActor->FindComponentByClass<UHealthComponent>())
	{
		HealthComponent->ChangeHealth(-Damage, GetOwner()); //owner of this weapon
	}
	
}
