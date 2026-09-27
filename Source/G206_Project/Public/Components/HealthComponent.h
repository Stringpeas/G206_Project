// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class G206_PROJECT_API UHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UHealthComponent();
	
	UFUNCTION(BlueprintCallable, Category = Health)
	void ReceiveDamage(float Amount);
	
	UFUNCTION(BlueprintCallable, Category = Health)
	void Heal(float Amount);

	UFUNCTION(BlueprintCallable, Category = Health)
	bool IsAlive();

protected:
	
	virtual void BeginPlay() override;

private:
	
	UPROPERTY(EditAnywhere, Category = Heath)
	float MaxHealth = 100.f;
	
	UPROPERTY(VisibleAnywhere, Category = Heath)
	float Health = 100.f;
	
};
