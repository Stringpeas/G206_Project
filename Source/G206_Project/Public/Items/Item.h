// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Item.generated.h"

class UStaticMeshComponent;
class UBoxComponent;
class ABaseCharacter;

UENUM(BlueprintType)
enum class EItemState : uint8{
	CurrentlyOnFloor,
	CurrentlyHeld,
	CurrentlyStowed
};

UENUM(BlueprintType)
enum class EItemStowType : uint8{
	None,
	Melee,
	Ranged
};

UCLASS()
class G206_PROJECT_API AItem : public AActor
{
	GENERATED_BODY()

private:
	
	UPROPERTY(VisibleAnywhere, Category = Components)
	TObjectPtr<UStaticMeshComponent> ItemMesh;
	
	UPROPERTY(VisibleAnywhere, Category = Components)
	TObjectPtr<UBoxComponent> CollisionBox;
	
	UPROPERTY(EditDefaultsOnly, Category = Item)
	FText ItemName;
	
	UPROPERTY(VisibleAnywhere, Category = Item)
	EItemState ItemState = EItemState::CurrentlyOnFloor;
	
	UPROPERTY(EditDefaultsOnly, Category = Item)
	EItemStowType StowType = EItemStowType::None;
	
	void AttachItemToSocket(FName SocketName);
	void SetItemWorldPhysics(bool bEnabled);

public:	
	// Sets default values for this actor's properties
	AItem();
	UFUNCTION(BlueprintCallable, Category = Item)
	void Equip(ABaseCharacter* NewOwner, FName HandSocket);
	UFUNCTION(BlueprintCallable, Category = Item)
	void Stow(FName StowSocket);
	UFUNCTION(BlueprintCallable, Category = Item)
	void DropItem();
	
	virtual void UseItem(ABaseCharacter* Char); //Different items should override this

	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	
	//===GETTERS AND SETTERS===
	FORCEINLINE EItemState GetItemState() const { return ItemState; }
	FORCEINLINE EItemStowType GetStowType() const { return StowType; }
	FORCEINLINE FText GetItemName() const { return ItemName; }
	FORCEINLINE bool CanBePickedUp() const { return ItemState == EItemState::CurrentlyOnFloor; }
	FORCEINLINE bool CanBeStowed() const { return StowType != EItemStowType::None; }
	//======
};
