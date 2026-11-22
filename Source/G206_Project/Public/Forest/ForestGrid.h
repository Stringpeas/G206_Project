// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Forest/ForestTypes.h"
#include "ForestGrid.generated.h"

class ARoom;
class ADoor;
class APlayerCharacter;
class AEndLantern;

UCLASS()
class G206_PROJECT_API AForestGrid : public AActor
{
	GENERATED_BODY()
    
private:    
    
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USceneComponent> Root;
    
	UPROPERTY(EditDefaultsOnly, Category = Grid)
	int Row = 5;
	UPROPERTY(EditDefaultsOnly, Category = Grid)
	int Col = 3;
    
    
	UPROPERTY(EditDefaultsOnly, Category = Grid)
	float RoomSize = 2000.f; //this is 20m x 20m when ur scaling a plane by 20 on x y
    
	UPROPERTY(EditDefaultsOnly, Category = Grid)
	TArray<TSubclassOf<ARoom>> RoomArray;
    
	UPROPERTY(EditInstanceOnly, Category = Grid)
	TObjectPtr<ARoom> StartRoom;
    
	UPROPERTY(EditDefaultsOnly, Category = Grid)
	int StartRow = 0;
    
	UPROPERTY(EditDefaultsOnly, Category = Grid)
	int StartCol = 1;
    
	UPROPERTY()
	TArray<TObjectPtr<ARoom>> CurrentOpenedRooms; //keep track of all the rooms we've placed in a 1d array
    
	UPROPERTY()
	TArray<TObjectPtr<ADoor>> CurrentSpawnedDoors; //keep track of all the doors we've placed
	
	UPROPERTY(EditDefaultsOnly, Category = Room)
	TSubclassOf<ADoor> DoorClass; //BP_Door i gotta make
	
	UPROPERTY(EditDefaultsOnly, Category = Room)
	TSubclassOf<AActor> DoorBlockerClass; //BP_TreeBlocker
	
	UPROPERTY()
	TObjectPtr<APlayerCharacter> PickingPlayer;
	
	UPROPERTY()
	TArray<TSubclassOf<ARoom>> PickChoices;
	
	int PickRow = 0;
	int PickCol = 0;
	
	int GetCellIndex(int r, int c);
	FVector GetCellWorldLocation(int r, int c) const;
	
	//===END GAME SEQUENCE=========
	UPROPERTY(EditDefaultsOnly, Category = EndSequence)
	TSubclassOf<AEndLantern> LanternClass;
	
	UPROPERTY(EditDefaultsOnly, Category = EndSequence)
	TSubclassOf<AActor> EndGameEnemyClass;
	
	UPROPERTY(EditDefaultsOnly, Category = EndSequence)
	FVector PlayerSpawnOffset = FVector(200.f, 0.f, 100.f);
	
	UPROPERTY(EditDefaultsOnly, Category = EndSequence)
	FVector EnemySpawnOffset = FVector(-200.f, 0.f, 300.f);
	
	UPROPERTY()
	TArray<TObjectPtr<AEndLantern>> CurrentSpawnedLanterns;
	
	FVector EscapeRoomLocation;
	
	UFUNCTION()
	void HandleLanternHeld(FVector RoomLocation);
	void FinishEndSequence();
    
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public: 
    
	// Sets default values for this actor's properties
	AForestGrid();
    
	// Called every frame
	//virtual void Tick(float DeltaTime) override;
    
	void OpenRoom(int r, int c, int index);
	void PlaceDoors(ARoom* room);
	
	void PlaceDoorUp(ARoom* room);
	void PlaceDoorDown(ARoom* room);
	void PlaceDoorLeft(ARoom* room);
	void PlaceDoorRight(ARoom* room);
	
	bool SpawnDoor(FVector SpawnLocation, int DoorRow, int DoorCol, EDoorDir DoorDir);
	void RemoveDoor(int DoorRow, int DoorCol, EDoorDir DoorDir);
	
	EDoorDir GetOppositeDir(EDoorDir Dir);
	
	bool IsInsideGrid(int r, int c);
	bool CellIsOccupied(int r, int c);
	
	UFUNCTION()
	void HandleDoorHeld(int32 r, int32 c, EDoorDir Dir, AActor* Interactor, const TArray<TSubclassOf<ARoom>>& Choices);

	UFUNCTION()
	void HandleRoomPicked(int index);
	
	ARoom* GetRoomAtIndex(int r, int c);
	
};