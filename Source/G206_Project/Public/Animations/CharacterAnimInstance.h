// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "Characters/CharacterTypes.h"
#include "CharacterAnimInstance.generated.h"


class ABaseCharacter;
class UCharacterMovementComponent;

UCLASS()
class G206_PROJECT_API UCharacterAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
	
private:
	
	UPROPERTY()
	TObjectPtr<ABaseCharacter> OwningCharacter;
	
	UPROPERTY()
	TObjectPtr<UCharacterMovementComponent> MovementComponent;
	
protected:
	
	UPROPERTY(BlueprintReadOnly, Category = Movement)
	float GroundSpeed = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = Movement)
	bool isFalling = false;
	
	UPROPERTY(BlueprintReadOnly, Category = State)
	ELifeState LifeState = ELifeState::Healthy;
	
	UPROPERTY(BlueprintReadOnly, Category = State)
	EHoldType HoldType = EHoldType::Default;
	
	UPROPERTY(BlueprintReadOnly, Category = State)
	EActionState ActionState = EActionState::Nothing;
	
	
	UFUNCTION()
	void AnimNotify_UseItemStart();
	UFUNCTION()
	void AnimNotify_UseItemEnd();
	
public:
	
	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;
	
};
