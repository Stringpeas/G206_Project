// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues


#include "Forest/ForestGrid.h"
#include "Forest/Room.h"

#include "Engine/Engine.h"


// Sets default values
AForestGrid::AForestGrid()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	Root = CreateDefaultSubobject<USceneComponent>("R");
	SetRootComponent(Root);
	
	bReplicates = true;

}
// Called when the game starts or when spawned
void AForestGrid::BeginPlay()
{
	Super::BeginPlay();
	
	if (!HasAuthority()) { return; } //clients should not spawn rooms
	
	CurrentOpenedRooms.SetNum(Row * Col);
	
	if (!IsValid(StartRoom))
	{
		if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Orange, "START ROOM IS NOT VALID!!! SET IT");} 
		return;
	}
	
	CurrentOpenedRooms[GetCellIndex(StartRow, StartCol)] = StartRoom;
	
	//testestetst TODO: remove
	for (int r = 0; r < Row; r++)
	{
		for (int c = 0; c < Col; c++)
		{
			OpenRoom(r, c);
		}
	}
	
}

void AForestGrid::OpenRoom(int r, int c)
{
	if (!HasAuthority()) { return; }
	if (!IsInsideGrid(r, c))
	{
		if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, "room you tried to open is not inside the grid");} 
		return;
	}
	if (CellIsOccupied(r, c))
	{
		if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, "cell is occupied cannot open room");} 
		return;
	}
	if (RoomArray.Num() <= 0)
	{
		if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, "nothing inside the possible room array");} 
		return;
	}
	
	//========================
	
	//random room for now
	int i = FMath::RandRange(0, RoomArray.Num() - 1);

	ARoom* NewRoom = GetWorld()->SpawnActor<ARoom>(RoomArray[i], GetCellWorldLocation(r, c), FRotator::ZeroRotator);
	
	if (!IsValid(NewRoom))
	{
		if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, "the room we tried to spawn is NOTT VALID");} 
		return;
	}

	CurrentOpenedRooms[GetCellIndex(r, c)] = NewRoom;
}

bool AForestGrid::IsInsideGrid(int r, int c)
{
	return r >= 0 && r < Row && c >= 0 && c < Col;
}

int AForestGrid::GetCellIndex(int r, int c)
{
	return r * Col + c;
	//0,1 = starting room  and should be Grid[1]
	// 0*3 + 1 = 1
	//1,1 = room right above starting room, should be Grid[4]
	// 1 * 3 + 1 = 4
}

FVector AForestGrid::GetCellWorldLocation(int r, int c) const
{
	return GetActorLocation() + FVector(r * RoomSize, c * RoomSize, 0.f);
	//the CENTRE of the room
	//get actor location is where the forest grid is placed in world
}



bool AForestGrid::CellIsOccupied(int r, int c)
{
	if (!IsInsideGrid(r, c)) { return false; }
	
	return IsValid(CurrentOpenedRooms[GetCellIndex(r, c)]);
}





