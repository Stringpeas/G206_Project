// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues


#include "Animations/CharacterAnimInstance.h"
#include "Characters/BaseCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"

void UCharacterAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
	
	OwningCharacter = Cast<ABaseCharacter>(TryGetPawnOwner());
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
	WeaponType = OwningCharacter->GetWeaponType();
	
}
