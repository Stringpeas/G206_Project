// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Fireplace.generated.h"


class UStaticMeshComponent;
class UBoxComponent;
class UInteractableComponent;
class AItem;

class UNiagaraComponent;


UCLASS()
class G206_PROJECT_API AFireplace : public AActor
{
	GENERATED_BODY()
private:
	
	UPROPERTY(VisibleAnywhere,  Category = Components)
	TObjectPtr<UBoxComponent> CollisionBox; //root
	
	UPROPERTY(VisibleAnywhere, Category = Components)
	TObjectPtr<UStaticMeshComponent> FireplaceMesh;
	
	UPROPERTY(VisibleAnywhere, Category = Components)
	TObjectPtr<UNiagaraComponent> FireParticles;
	
	UPROPERTY(VisibleAnywhere, Category = Components)
	TObjectPtr<UInteractableComponent> InteractableComponent;
	
public:	
	// Sets default values for this actor's properties
	AFireplace();
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UFUNCTION()
	void HandleHoldCompleted(AActor* Interactor);
	
public:	
	// Called every frame
	//virtual void Tick(float DeltaTime) override;

};
