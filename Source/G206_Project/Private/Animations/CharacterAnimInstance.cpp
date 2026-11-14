// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues


#include "Animations/CharacterAnimInstance.h"
#include "Characters/BaseCharacter.h"
#include "Characters/PlayerCharacter.h"
#include "Items/Weapons/MeleeWeapon.h"
#include "GameFramework/CharacterMovementComponent.h"


void UCharacterAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
	
	OwningCharacter = Cast<ABaseCharacter>(TryGetPawnOwner());
	OwningPlayer = Cast<APlayerCharacter>(OwningCharacter);

	if (OwningCharacter) {
		MovementComponent = OwningCharacter->GetCharacterMovement();
	}
	
}

void UCharacterAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	if (!OwningCharacter || !MovementComponent)
	{
		return;
	}

	GroundSpeed = MovementComponent->Velocity.Size2D();
	isFalling = MovementComponent->IsFalling();
	LifeState = OwningCharacter->GetLifeState();
	HoldType = OwningCharacter->GetHoldType();
	ActionState = OwningCharacter->GetActionState();
	
	//UPPER BODY WEIGHT FOR ANIMATIONS - SPLIT THE BODY IN HALF // 0 = legs only // 1 = arms hold pose
	float TargetUpperBodyWeight = 0.0f;
	if ( HoldType != EHoldType::Default && LifeState != ELifeState::Downed && LifeState != ELifeState::Dead)
	{
		TargetUpperBodyWeight = 1.0f;
	}else
	{
		TargetUpperBodyWeight = 0.0f;
	}
	UpperBodyWeight = FMath::FInterpTo(UpperBodyWeight, TargetUpperBodyWeight, DeltaSeconds, 5.0f);
	
	//ARM ROTATIONS
	float TargetArmRotation = 0;

	if (LifeState != ELifeState::Downed && LifeState != ELifeState::Dead)
	{
		TargetArmRotation = OwningCharacter->GetBaseAimRotation().Pitch;
		TargetArmRotation = FRotator::NormalizeAxis(TargetArmRotation); //0 360 to  -180 180
	}
		
	if (HoldType != EHoldType::Ranged) //guns have more range of motion
	{
		TargetArmRotation = FMath::Clamp(TargetArmRotation, -15.f, 35.f);
	}else {
		TargetArmRotation = FMath::Clamp(TargetArmRotation, -75.f, 75.f);
	}
	ArmRotation = FMath::FInterpTo(ArmRotation, TargetArmRotation, DeltaSeconds, 5.0f);
	
}

void UCharacterAnimInstance::AnimNotify_UseItemStart()
{
	if (!OwningCharacter || !MovementComponent) //name has to match the notify
	{
		return;
		
		
	}
	
	OwningCharacter->SetActionState(EActionState::Busy);

}

void UCharacterAnimInstance::AnimNotify_UseItemEnd()
{
	if (!OwningCharacter || !MovementComponent)
	{
		return;
	}
	
	OwningCharacter->SetActionState(EActionState::Nothing);
	
}

void UCharacterAnimInstance::AnimNotify_StartSweeping()
{
	if (!OwningPlayer || !MovementComponent)
	{
		return;
	}

	if (AMeleeWeapon* Weapon = Cast<AMeleeWeapon>(OwningPlayer->GetMainHandItem()))
	{
		Weapon->StartSweeping(); //server sweeps
	}
}

void UCharacterAnimInstance::AnimNotify_EndSweeping()
{
	if (!OwningPlayer || !MovementComponent)
	{
		return;
	}

	if (AMeleeWeapon* Weapon = Cast<AMeleeWeapon>(OwningPlayer->GetMainHandItem()))
	{
		Weapon->EndSweeping();
	}

}
