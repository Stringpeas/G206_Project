// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BloodAltar.generated.h"

class UStaticMeshComponent;
class UBoxComponent;
class UInteractableComponent;
class UPointLightComponent;
class UNiagaraSystem;
class USoundBase;
class UNiagaraComponent;

UCLASS()
class G206_PROJECT_API ABloodAltar : public AActor
{
	GENERATED_BODY()
private:
	
	UPROPERTY(EditDefaultsOnly, Category = Altar)
	TObjectPtr<USoundBase> UseSound;
	
	UPROPERTY(EditDefaultsOnly, Category = Altar)
	TObjectPtr<UNiagaraSystem> UseEffect;
	
	UPROPERTY(VisibleAnywhere,  Category = Altar)
	TObjectPtr<UBoxComponent> CollisionBox; //root

	UPROPERTY(VisibleAnywhere, Category = Altar)
	TObjectPtr<UStaticMeshComponent> AltarMesh;
	
	UPROPERTY(VisibleAnywhere, Category = Altar)
	TObjectPtr<UNiagaraComponent> AltarParticles;
	
	UPROPERTY(VisibleAnywhere, Category = Altar)
	TObjectPtr<UPointLightComponent> AltarLight;
	
	UPROPERTY(VisibleAnywhere, Category = Altar)
	TObjectPtr<UInteractableComponent> InteractableComponent;
	
	UPROPERTY(EditDefaultsOnly, Category = Altar)
	float SacrificePercent = 0.65f;
	
	UFUNCTION(NetMulticast, Reliable)
	void Multicast_PlayUseEffects();
	
public:	

	ABloodAltar();
	


protected:

	virtual void BeginPlay() override;
	
	UFUNCTION()
	void HandleHoldCompleted(AActor* Interactor);
	
};
