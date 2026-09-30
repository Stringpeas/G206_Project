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

public:
	// Sets default values for this character's properties
	ABaseCharacter();
	
	virtual void Tick(float DeltaTime) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:
	
	UPROPERTY(EditInstanceOnly, Category = State)
	ELifeState LifeState = ELifeState::Healthy;
	
	UPROPERTY(VisibleAnywhere, Category = Components)
	TObjectPtr<UHealthComponent> HealthComponent;
	
	
public:
	FORCEINLINE ELifeState GetLifeState() const { return LifeState; }

};
