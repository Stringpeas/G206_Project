// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues

#pragma once

#include "CoreMinimal.h"
#include "Forest/ForestTypes.h"
#include "GameFramework/Actor.h"
#include "Door.generated.h"

class UStaticMeshComponent;
class UBoxComponent;
class UInteractableComponent;
class ARoom;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_FiveParams(FOnDoorHeld, int32, Row, int32, Col, EDoorDir, Dir, AActor*, Interactor, const TArray<TSubclassOf<ARoom>>&, Choices);

UCLASS()
class G206_PROJECT_API ADoor : public AActor
{
	GENERATED_BODY()
    
private:    
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USceneComponent> Root;
    
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> TallGrass;
    
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UBoxComponent> CollisionBox; //blocks players + the interact trace. size it 

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UInteractableComponent> InteractableComponent;
    
	EDoorDir Dir = EDoorDir::Up;
	
	int DoorRow = 0;
	int DoorCol = 0;
    
	UPROPERTY(VisibleAnywhere)
	TArray<TSubclassOf<ARoom>> RoomChoices;
    
	
	UFUNCTION()
	void HandleHoldCompleted(AActor* Interactor);
    
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public: 
    
	ADoor();
	
	UPROPERTY(BlueprintAssignable)
	FOnDoorHeld OnDoorHeld;
	
	void SetCol(int col_) { DoorCol = col_; }
	void SetRow(int row_) { DoorRow = row_; }
	void SetDir(EDoorDir dir_) { Dir = dir_; }
	
	int GetCol() { return DoorCol; }
	int GetRow() { return DoorRow; }
	EDoorDir GetDir() { return Dir; }
	
	void SetRoomChoices(const TArray<TSubclassOf<ARoom>>& Choices) { RoomChoices = Choices; }
	
};