// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InteractableComponent.generated.h"

class UMaterialInterface;


DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHoldCompleted, AActor*, Interactor);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHoldCharged, AActor*, Interactor);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class G206_PROJECT_API UInteractableComponent : public UActorComponent
{
	GENERATED_BODY()

private:
	
	UPROPERTY(VisibleDefaultsOnly)
	int CurrentHoldCharge = 0;
	UPROPERTY(EditDefaultsOnly)
	int MaxHoldCharge = 0;
	
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UMaterialInterface> OutlineMaterial;
	
public:	
	// Sets default values for this component's properties
	UInteractableComponent();
	
	bool AddHoldCharge(AActor* Interactor);
	
	void ShowOutline();
	void HideOutline();
	
	FString GetPromptText() const;
	
	virtual void Deactivate() override;
	
	UPROPERTY(BlueprintAssignable, Category = Interact)
	FOnHoldCompleted OnHoldCompleted;
	
	UPROPERTY(BlueprintAssignable, Category = Interact)
	FOnHoldCharged OnHoldCharged;
	
	FORCEINLINE int GetCurrentHoldCharge() const { return CurrentHoldCharge; }
	FORCEINLINE int GetMaxHoldCharge() const { return MaxHoldCharge; }
	
	
	
		
};
