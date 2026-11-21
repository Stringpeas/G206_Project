// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EndLantern.generated.h"

class UStaticMeshComponent;
class UBoxComponent;
class UInteractableComponent;
class UPointLightComponent;

class UNiagaraComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLanternHeld, FVector, LanternLocation);

UCLASS()
class G206_PROJECT_API AEndLantern : public AActor
{
	GENERATED_BODY()
	
private:
	
	UPROPERTY(VisibleAnywhere,  Category = Components)
	TObjectPtr<UBoxComponent> CollisionBox; //root
	
	UPROPERTY(VisibleAnywhere, Category = Components)
	TObjectPtr<UStaticMeshComponent> LanternMesh;
	
	UPROPERTY(VisibleAnywhere, Category = Components)
	TObjectPtr<UNiagaraComponent> LanternParticles;
	
	UPROPERTY(VisibleAnywhere, Category = Components)
	TObjectPtr<UPointLightComponent> LanternLight;
	
	UPROPERTY(VisibleAnywhere, Category = Components)
	TObjectPtr<UInteractableComponent> InteractableComponent;
	
public:	
	// Sets default values for this actor's properties
	AEndLantern();
	
	FOnLanternHeld OnLanternHeld;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UFUNCTION()
	void HandleHoldCompleted(AActor* Interactor);
	
public:
	
	virtual void Tick(float DeltaTime) override;
};
