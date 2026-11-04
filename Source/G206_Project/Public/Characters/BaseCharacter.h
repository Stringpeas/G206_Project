// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues

#pragma once

#include "CoreMinimal.h"
#include "CharacterTypes.h"
#include "GameFramework/Character.h"
#include "BaseCharacter.generated.h"

class UHealthComponent;
class UNiagaraSystem;

UCLASS()
class G206_PROJECT_API ABaseCharacter : public ACharacter
{
	GENERATED_BODY()

private:
	//i worry that i lost the vision of base character.h
	//for now i will abuse them and treat them as just an extension to player character
	float DefaultSpeed = 0.0f;
	FRotator DefaultRotationRate = FRotator::ZeroRotator;
	
	//===SPEED ITEM BUFFS===
	UPROPERTY(ReplicatedUsing = OnRep_DefaultSpeedMultiplier)
	float DefaultSpeedMultiplier = 1.0f;
	
	FTimerHandle SpeedMultiplierTimer;
	void EndSpeedBuff();
	//======
	
	
	
protected:
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Components)
	TObjectPtr<UHealthComponent> HealthComponent;
	
	UPROPERTY(EditDefaultsOnly, Category = Effects)
	TObjectPtr<UNiagaraSystem> TakeDamageEffect;
	
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	EActionState ActionState = EActionState::Nothing;
	
	UPROPERTY(EditDefaultsOnly, Category = Movement)
	float InjuredSpeedDivider = 1.25f;
	
	UPROPERTY(EditDefaultsOnly, Category = Movement)
	float BusySpeedDivider = 1.25f;
	
	UPROPERTY(EditDefaultsOnly, Category = Movement)
	float DownedSpeedDivider = 2.25f;
	
	UPROPERTY(EditDefaultsOnly, Category = Movement)
	float BusyRotationDivider = 2.25f;

public:
	
	// Sets default values for this character's properties
	ABaseCharacter();
	
	void ApplyMovementChanges();
	
	bool ApplySpeedBuff(float Multiplier, float Duration);
	
	virtual void Tick(float DeltaTime) override;

	
	ELifeState GetLifeState() const;
	virtual EHoldType GetHoldType() const { return EHoldType::Default; } 
	EActionState GetActionState() const { return ActionState; }
	
	UHealthComponent* GetHealthComponent() const { return HealthComponent; }
	
	void SetDefaultWalkSpeed(float NewSpeed);
	void SetActionState(EActionState NewState);
	
	//===MATERIALS===
	UFUNCTION()
	virtual void HandleLifeStateChanged(ELifeState NewLifeState);
	
	UFUNCTION()
	void HandleHealthChanged(UHealthComponent* HealthComp, float OldValue, float NewValue);
	
	//===REPLICATING SPEED BUFF
	UFUNCTION()
	void OnRep_DefaultSpeedMultiplier();
	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
