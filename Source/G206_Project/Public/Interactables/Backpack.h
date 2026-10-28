// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Backpack.generated.h"


class UStaticMeshComponent;
class UBoxComponent;
class UInteractableComponent;
class AItem;

UCLASS()
class G206_PROJECT_API ABackpack : public AActor
{
	GENERATED_BODY()
	
private:
	
	UPROPERTY(VisibleAnywhere,  Category = Components)
	TObjectPtr<UBoxComponent> CollisionBox; //root
	
	UPROPERTY(VisibleAnywhere, Category = Components)
	TObjectPtr<UStaticMeshComponent> BackpackMesh;
	
	UPROPERTY(VisibleAnywhere, Category = Components)
	TObjectPtr<UInteractableComponent> InteractableComponent;
	
	UPROPERTY(EditDefaultsOnly, Category = Backpack)
	TObjectPtr<UStaticMesh> OpenedMesh; //swap to this mesh when 
	
	UPROPERTY(EditDefaultsOnly, Category = Backpack)
	TArray<TSubclassOf<AItem>> AvailableItems;
	
	UPROPERTY(EditDefaultsOnly, Category = Backpack)
	float MinImpulsePower = 500; //swap to this mesh when 
	
	UPROPERTY(EditDefaultsOnly, Category = Backpack)
	float MaxImpulsePower = 1000;
	
	UPROPERTY(VisibleAnywhere, ReplicatedUsing = OnRep_CurrentCharge, Category = Backpack)
	int CurrentCharge = 0;
	
	UPROPERTY(EditDefaultsOnly, Category = Backpack)
	int MaxCharge = 2;
	
protected:
	
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	void OpenBackpack();
	void JiggleBackpack();
	void ApplyEmptyLook();
	
	UFUNCTION()
	void HandleHoldCompleted(AActor* Interactor);
	
	UFUNCTION()
	void HandleHoldCharged(AActor* Interactor);
	
	UFUNCTION()
	void OnRep_CurrentCharge();

public:	
	// Sets default values for this actor's properties
	ABackpack();
	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
};

