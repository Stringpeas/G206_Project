// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Characters/CharacterTypes.h"
#include "HealthComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnHealthChanged, UHealthComponent*, HealthComponent, float, OldValue, float, NewValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLifeStateChanged, ELifeState, NewLifeState);


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class G206_PROJECT_API UHealthComponent : public UActorComponent
{
	GENERATED_BODY()
	
private:
	
	UPROPERTY(EditAnywhere, Category = Health)
	float MaxHealth = 100.f;
	
	UPROPERTY(VisibleAnywhere, ReplicatedUsing = OnRep_Health, Category = Health)
	float Health = 100.f;
	
	UPROPERTY(VisibleAnywhere, ReplicatedUsing = OnRep_LifeState, Category = Health)
	ELifeState LifeState = ELifeState::Healthy;
	
	void UpdateLifeState();
	
	//===DEATH TIMJER STUFF===
	//player only, enemies will just instantly die and skip the downed life state
	UPROPERTY(EditAnywhere, Category = Health)
	float DeathTimerCount = 25.f;
	FTimerHandle DeathTimer;
	bool DeathTimerWentOff = false;
	void StartDeathTimer();
	void ClearDeathTimer();
	void OnDeathTimerFinished();


public:	
	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
	UHealthComponent();
	
	UFUNCTION(BlueprintCallable, Category = Health)
	bool ChangeHealth(float Amount);

	UFUNCTION(BlueprintCallable, Category = Health)
	bool CanChangeHealth();
	
	UPROPERTY(BlueprintAssignable, Category = Health)
	FOnHealthChanged OnHealthChanged;
	
	UPROPERTY(BlueprintAssignable, Category = Health)
	FOnLifeStateChanged OnLifeStateChanged;
	
	UFUNCTION(BlueprintCallable, Category = Health)
	ELifeState GetLifeState() const { return LifeState; }
	
	UFUNCTION(BlueprintCallable, Category = Health)
	float GetHealth() const { return Health; }
	
	void Revive();
	
protected:
	
	virtual void BeginPlay() override;
	
	//===RPCs ETC===
	UFUNCTION()
	void OnRep_Health(float OldHealth);
	
	UFUNCTION()
	void OnRep_LifeState();
	//===
	
};
