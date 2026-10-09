// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interfaces/InteractInterface.h"
#include "Item.generated.h"

class UStaticMeshComponent;
class UBoxComponent;
class USceneComponent;
class UMaterialInterface;


UENUM(BlueprintType)
enum class EItemState : uint8{
	CurrentlyOnFloor,
	CurrentlyHeld,
	CurrentlyStowed
};

UCLASS()
class G206_PROJECT_API AItem : public AActor, public IInteractInterface
{
	GENERATED_BODY()

private:
	
	UPROPERTY(VisibleAnywhere, Category = Components)
	TObjectPtr<UStaticMeshComponent> ItemMesh;
	
	UPROPERTY(VisibleAnywhere, Category = Components)
	TObjectPtr<UBoxComponent> CollisionBox;
	
	UPROPERTY(VisibleAnywhere, ReplicatedUsing = OnRep_ItemState, Category = Item)
	EItemState ItemState = EItemState::CurrentlyOnFloor;
	
	UPROPERTY(EditDefaultsOnly, Category = Socket)
	FName MainHandSocketName;

	UPROPERTY(EditDefaultsOnly, Category = Socket)
	FName OffHandSocketName;
	
	UPROPERTY(EditDefaultsOnly, Category = Materials)
	TObjectPtr<UMaterialInterface> OutlineMaterial;
	
	//===REPLICATE===
	void SetItemStateOnServer(EItemState NewItemState);
	
	UFUNCTION()
	void OnRep_ItemState();
	//======
	
	void AttachItemToSocket(USceneComponent* HolderMesh, FName SocketName);
	void SetItemWorldPhysics(bool bEnabled);

public:	
	// Sets default values for this actor's properties
	AItem();
	UFUNCTION(BlueprintCallable, Category = Item)
	void Equip(USceneComponent* HolderMesh);
	UFUNCTION(BlueprintCallable, Category = Item)
	void Stow(USceneComponent* HolderMesh);
	UFUNCTION(BlueprintCallable, Category = Item)
	void DropItem();
	
	virtual void UseItem(); //Different items should override this
	
	//===INTERACT INTERFACE===
	virtual void BeginHover() override;
	virtual void EndHover() override;
	//======
	
	//===REPLICATION
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	//===
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	
	//===GETTERS AND SETTERS===
	FORCEINLINE EItemState GetItemState() const { return ItemState; }
	FORCEINLINE bool CanBePickedUp() const { return ItemState == EItemState::CurrentlyOnFloor; }
	//======
};
