// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ForestGrid.generated.h"


class ARoom;
UCLASS()
class G206_PROJECT_API AForestGrid : public AActor
{
	GENERATED_BODY()
	
private:	
	// Sets default values for this actor's properties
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
	
	bool IsInsideGrid(int r, int c);
	bool CellIsOccupied(int r, int c);
	
	int GetCellIndex(int r, int c);
	FVector GetCellWorldLocation(int r, int c) const;
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	AForestGrid();
	// Called every frame
	//virtual void Tick(float DeltaTime) override;
	void OpenRoom(int r, int c);
};
