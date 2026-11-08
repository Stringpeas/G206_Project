// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues

#pragma once

#include "CoreMinimal.h"
#include "Forest/ForestTypes.h"
#include "GameFramework/Actor.h"
#include "Room.generated.h"

class UChildActorComponent;

UCLASS()
class G206_PROJECT_API ARoom : public AActor
{
	GENERATED_BODY()
    
private:    
	// Sets default values for this actor's properties
    
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USceneComponent> Root;
    
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UChildActorComponent> PackedLevelActor;
	
	int RoomRow = 0;
	int RoomCol = 0;
	
	//bool SpawnDoor(FVector SpawnLocation, FRotator SpawnRotation, EDoorDir Dir);
    
protected:
    
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public: 
    
	ARoom();
	// Called every frame
	//virtual void Tick(float DeltaTime) override;
	//bool SetUpRoom();
	
	//UP = THE RED ARROW = THE POSITIVE X DIRECTION IN UE
	UPROPERTY(EditDefaultsOnly, Category = Room)
	bool bDoorUp = true;
    
	//NEG X
	UPROPERTY(EditDefaultsOnly, Category = Room)
	bool bDoorDown = true;
    
	//NEG Y
	UPROPERTY(EditDefaultsOnly, Category = Room)
	bool bDoorLeft = true;
    
	//POS Y
	UPROPERTY(EditDefaultsOnly, Category = Room)
	bool bDoorRight = true;
	
	bool SetUpRoom(int Row, int Col);
    
	void SetRow(int row_) { RoomRow = row_; };
	void SetCol(int col_) { RoomCol = col_; };
	
	int GetRow() { return RoomRow; };
	int GetCol() { return RoomCol; };
};