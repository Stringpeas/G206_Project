// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues

#pragma once

#include "CoreMinimal.h"
#include "CharacterTypes.h"
#include "GameFramework/Character.h"
#include "BaseCharacter.generated.h"

class UHealthComponent;

UCLASS()
class G206_PROJECT_API ABaseCharacter : public ACharacter
{
	GENERATED_BODY()

private:
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Components, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UHealthComponent> HealthComponent;

	float DefaultSpeed = 0.0f;
	FRotator DefaultRotationRate = FRotator::ZeroRotator;
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	EActionState ActionState = EActionState::Nothing;
	
	UPROPERTY(EditDefaultsOnly, Category = Movement)
	float BusySpeedDivider = 1.25f;
	
	UPROPERTY(EditDefaultsOnly, Category = Movement)
	float BusyRotationDivider = 2.25f;

public:
	
	// Sets default values for this character's properties
	ABaseCharacter();
	void ApplyMovementChanges();
	virtual void Tick(float DeltaTime) override;

	
	ELifeState GetLifeState() const;
	virtual EHoldType GetHoldType() const { return EHoldType::Default; } 
	EActionState GetActionState() const { return ActionState; }
	
	void SetDefaultWalkSpeed(float NewSpeed);
	void SetActionState(EActionState NewState);
	
};
