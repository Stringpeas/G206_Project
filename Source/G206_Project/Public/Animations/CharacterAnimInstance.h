// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "Characters/CharacterTypes.h"
#include "CharacterAnimInstance.generated.h"


class ABaseCharacter;
class APlayerCharacter;
class UCharacterMovementComponent;

UCLASS()
class G206_PROJECT_API UCharacterAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
	
private:
	
	//TODO just so i dont forget... i prob dont need both
	UPROPERTY()
	TObjectPtr<ABaseCharacter> OwningCharacter;

	UPROPERTY()
	TObjectPtr<APlayerCharacter> OwningPlayer; //... i have to fix this, just cast to player ignore owning char
	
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
	
	UPROPERTY(BlueprintReadOnly, Category = Animations)
    float UpperBodyWeight = 0.f;
	
	UPROPERTY(BlueprintReadOnly, Category = Animations)
	float ArmRotation = 0.f;
	
	UFUNCTION()
	void AnimNotify_UseItemStart();
	UFUNCTION()
	void AnimNotify_UseItemEnd();
	
	UFUNCTION()
	void AnimNotify_StartSweeping();
	UFUNCTION()
	void AnimNotify_EndSweeping();

public:
	
	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;
	
};
