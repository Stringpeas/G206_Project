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
	
	UPROPERTY(VisibleAnywhere, ReplicatedUsing = OnRep_Opened, Category = Backpack)
	bool bOpened = false;
	
	UPROPERTY(EditDefaultsOnly, Category = Backpack)
	TObjectPtr<UStaticMesh> OpenedMesh; //swap to this mesh when 
	
	UPROPERTY(EditDefaultsOnly, Category = Backpack)
	TArray<TSubclassOf<AItem>> AvailableItems;
	
protected:
	
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	void OpenBackpack();
	
	UFUNCTION()
	void HandleHoldCompleted(AActor* Interactor);
	
	UFUNCTION()
	void OnRep_Opened();

public:	
	// Sets default values for this actor's properties
	ABackpack();
	
	
};

