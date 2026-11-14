// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues

#include "Components/InteractableComponent.h"
#include "Components/MeshComponent.h"
#include "Engine/Engine.h"

// Sets default values for this component's properties
UInteractableComponent::UInteractableComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;
	bAutoActivate = true;
}

bool UInteractableComponent::AddHoldCharge(AActor* Interactor)
{
	
	if (!IsActive() || MaxHoldCharge == 0) { return false; }
	
	CurrentHoldCharge++;
	OnHoldCharged.Broadcast(Interactor);
	
	if (CurrentHoldCharge < MaxHoldCharge)
	{
		if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Cyan,"currentHoldCharge is charging...");
		return true;
	}
	
	if (CurrentHoldCharge >= MaxHoldCharge)
	{
		
		if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Green,"currentHoldCharge == maxHoldCharge! hold logic happens now");
		
		CurrentHoldCharge = 0;
		
		OnHoldCompleted.Broadcast(Interactor);
		return true;
	}
	
	return true;
	
}

void UInteractableComponent::ShowOutline()
{
	if (!IsActive() || !OutlineMaterial) { return; }
	
	TArray<UMeshComponent*> MeshList;
	GetOwner()->GetComponents<UMeshComponent>(MeshList);
	
	for (UMeshComponent* Mesh : MeshList)
	{
		Mesh->SetOverlayMaterial(OutlineMaterial);
	}
}

void UInteractableComponent::HideOutline()
{
	TArray<UMeshComponent*> MeshList;
	GetOwner()->GetComponents<UMeshComponent>(MeshList);
	
	for (UMeshComponent* Mesh : MeshList)
	{
		Mesh->SetOverlayMaterial(nullptr);
	}
}

FString UInteractableComponent::GetPromptText() const
{

	if (!IsActive()) { return ""; } //ret nothing
	
	if (MaxHoldCharge > 0) { return "Hold E"; } //things that need to be held
	
	return "Tap E"; //items

}


void UInteractableComponent::Deactivate()
{
	Super::Deactivate();
	HideOutline();
}





