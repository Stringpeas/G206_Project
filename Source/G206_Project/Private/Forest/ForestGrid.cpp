// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues


#include "Forest/ForestGrid.h"
#include "Forest/Room.h"
#include "Forest/Door.h"
#include "Engine/Engine.h"

#include "Characters/PlayerCharacter.h"
#include "Interactables/EndLantern.h"

#include "GameFramework/PlayerState.h"

#include "Game/GameStateG206.h"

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
    
    CurrentOpenedRooms.SetNum(Row * Col); //all cells live in a 1d array // index = row * Col + col
    
    if (!IsValid(StartRoom))
    {
       if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Orange, "START ROOM IS NOT VALID!!! SET IT");} 
       return;
    }
    
    CurrentOpenedRooms[GetCellIndex(StartRow, StartCol)] = StartRoom; //start room needs to be hand placed
    StartRoom->SetUpRoom(StartRow, StartCol);
    PlaceDoors(StartRoom);
}

void AForestGrid::OpenRoom(int r, int c, int index)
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
	ARoom* NewRoom = GetWorld()->SpawnActor<ARoom>(PickChoices[index], GetCellWorldLocation(r, c), FRotator::ZeroRotator);
    
    if (!IsValid(NewRoom))
    {
       if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, "the room we tried to spawn is NOTT VALID");} 
       return;
    }

    CurrentOpenedRooms[GetCellIndex(r, c)] = NewRoom;
    NewRoom->SetUpRoom(r, c);
	PlaceDoors(NewRoom);
	
	AGameStateG206* GameState = GetWorld()->GetGameState<AGameStateG206>(); //check gameste
	
	if (r == Row - 1 && !GameState->bEscaping) //the top row gets a lantern
	{
		AEndLantern* EndLantern = GetWorld()->SpawnActor<AEndLantern>(LanternClass, NewRoom->GetActorLocation() + FVector(0,0,150), FRotator::ZeroRotator);
		
		EndLantern->OnLanternHeld.AddDynamic(this, &AForestGrid::HandleLanternHeld);
		
		CurrentSpawnedLanterns.Add(EndLantern);
	}
	
}

void AForestGrid::PlaceDoors(ARoom* room)
{

	PlaceDoorUp(room);
	PlaceDoorDown(room);
	PlaceDoorLeft(room);
	PlaceDoorRight(room);
	
}

void AForestGrid::PlaceDoorUp(ARoom* room)
{
	//check every direction around the room we want to place
	//(UP DIRECTION CASE vvv same for down lef t right)
	//
	//first crawl RoomRow+1 and check vvv (row + 1 for up)
	//
	//is RoomRow+1 even inside the grid?
	//IF NO edge of the map -> nothing (or a blocker later if bDoorUp)
	//
	//in the dir you checked, the room is NOT already opened
	// ->we cant check their bDoorDown, there is no room there yet
	// ->do WE have a bDoorUp?
	// IF SO spawn a door
	// IF NO nada
	//
	//in the dir you checked, the room IS already opened
	// do THEY have a bDoorDown (opposite)?
	// IF SO, their door was pointing at us, delete that door
	//
	// now do WE have a bDoorUp and THEY have a bDoorDown?
	// IF BOTH open for free rooms are connected nothing else to do
	// IF ONLY ONE of has a door -> a door is not meant to be there -> spawn a blocker / barricade
	// IF NEITHER do nada, its just our wall
	
	FVector RoomLocation = room->GetActorLocation();
	FVector SpawnLocation(0.0f, 0.0f, 0.0f);
	FRotator SpawnRotation(0.0f, 0.0f, 0.0f);

	int RoomCol = room->GetCol();
	int RoomRow = room->GetRow();
	
	int UpRow = RoomRow + 1;
	int UpCol = RoomCol;
	
	if (!IsInsideGrid(UpRow, UpCol))
	{
		//edge of the map... if we have a hole on this side, plug it
		if (room->bDoorUp)
		{
			SpawnLocation = FVector(RoomSize / 2, 0.f, 0.f);
			GetWorld()->SpawnActor<AActor>(DoorBlockerClass, SpawnLocation + RoomLocation, SpawnRotation);
		}
		return;
	}
	
	if (!CellIsOccupied(UpRow, UpCol))
	{
		//room above is not opened... and if WE have a bDoorUp!! spawn a door!
		if (room->bDoorUp)
		{
			SpawnLocation = FVector(RoomSize / 2, 0.f, 0.f);
			SpawnDoor(SpawnLocation + RoomLocation, RoomRow, RoomCol, EDoorDir::Up);
		}
		
	}else {
		//room above is already open... if they had a door down, remove it / open it for free
		ARoom* UpNeighbour = GetRoomAtIndex(UpRow, UpCol);
		
		if (UpNeighbour->bDoorDown)
		{
			RemoveDoor(UpRow, UpCol, EDoorDir::Down);
		}
		
		//exactly one of us has a door n it would open into a wall so plug it
		if ((room->bDoorUp && !UpNeighbour->bDoorDown) || (!room->bDoorUp && UpNeighbour->bDoorDown))
		{
			SpawnLocation = FVector(RoomSize / 2, 0.f, 0.f);
			GetWorld()->SpawnActor<AActor>(DoorBlockerClass, SpawnLocation + RoomLocation, SpawnRotation);
		}
		
	}
	
}
void AForestGrid::PlaceDoorDown(ARoom* room)
{
	FVector RoomLocation = room->GetActorLocation();
	FVector SpawnLocation(0.0f, 0.0f, 0.0f);
	FRotator SpawnRotation(0.0f, 0.0f, 0.0f);

	int RoomCol = room->GetCol();
	int RoomRow = room->GetRow();
	
	int NewRow = RoomRow - 1;
	int NewCol = RoomCol;
	
	if (!IsInsideGrid(NewRow, NewCol))
	{
		//edge of the map... if we have a hole on this side, plug it
		if (room->bDoorDown)
		{
			SpawnLocation = FVector(-RoomSize / 2, 0.f, 0.f);
			GetWorld()->SpawnActor<AActor>(DoorBlockerClass, SpawnLocation + RoomLocation, SpawnRotation);
		}
		return;
	}
	
	if (!CellIsOccupied(NewRow, NewCol))
	{
		//room below is not opened... and if WE have a bDoorDown!! spawn a door!
		if (room->bDoorDown)
		{
			SpawnLocation = FVector(-RoomSize / 2, 0.f, 0.f);
			SpawnDoor(SpawnLocation + RoomLocation, RoomRow, RoomCol, EDoorDir::Down);
		}
		
	}else {
		//room below is already open... if they had a door UP, remove it / open it for free
		ARoom* Neighbour = GetRoomAtIndex(NewRow, NewCol);
		
		if (Neighbour->bDoorUp)
		{
			RemoveDoor(NewRow, NewCol, EDoorDir::Up);
		}
		
		//ONLY ONE of us has a door so put a blocker
		if ((room->bDoorDown && !Neighbour->bDoorUp) || (!room->bDoorDown && Neighbour->bDoorUp))
		{
			SpawnLocation = FVector(-RoomSize / 2, 0.f, 0.f);
			GetWorld()->SpawnActor<AActor>(DoorBlockerClass, SpawnLocation + RoomLocation, SpawnRotation);
		}
		
	}
}
void AForestGrid::PlaceDoorLeft(ARoom* room)
{
	FVector RoomLocation = room->GetActorLocation();
	FVector SpawnLocation(0.0f, 0.0f, 0.0f);
	FRotator SpawnRotation(0.0f, 0.0f, 0.0f);

	int RoomCol = room->GetCol();
	int RoomRow = room->GetRow();
	
	int NewRow = RoomRow;
	int NewCol = RoomCol - 1;
	
	if (!IsInsideGrid(NewRow, NewCol))
	{
		//edge of the map... if we have a hole on this side, plug it
		if (room->bDoorLeft)
		{
			SpawnLocation = FVector(0, -RoomSize / 2, 0.f);
			GetWorld()->SpawnActor<AActor>(DoorBlockerClass, SpawnLocation + RoomLocation, SpawnRotation);
		}
		return;
	}
	
	if (!CellIsOccupied(NewRow, NewCol))
	{
		//room below is not opened... and if WE have a bDoorLEFT!! spawn a door!
		if (room->bDoorLeft)
		{
			SpawnLocation = FVector(0, -RoomSize / 2, 0.f);
			SpawnDoor(SpawnLocation + RoomLocation, RoomRow, RoomCol, EDoorDir::Left);
		}
		
	}else {
		//room left is already open... if they had a door RIGHT, remove it / open it for free
		ARoom* Neighbour = GetRoomAtIndex(NewRow, NewCol);
		
		if (Neighbour->bDoorRight)
		{
			RemoveDoor(NewRow, NewCol, EDoorDir::Right);
		}
		
		//ONLY ONE of us has a door so put a blocker
		if ((room->bDoorLeft && !Neighbour->bDoorRight) || (!room->bDoorLeft && Neighbour->bDoorRight))
		{
			SpawnLocation = FVector(0, -RoomSize / 2, 0.f);
			GetWorld()->SpawnActor<AActor>(DoorBlockerClass, SpawnLocation + RoomLocation, SpawnRotation);
		}
		
	}
	
}
void AForestGrid::PlaceDoorRight(ARoom* room)
{
	FVector RoomLocation = room->GetActorLocation();
	FVector SpawnLocation(0.0f, 0.0f, 0.0f);
	FRotator SpawnRotation(0.0f, 0.0f, 0.0f);

	int RoomCol = room->GetCol();
	int RoomRow = room->GetRow();
	
	int NewRow = RoomRow;
	int NewCol = RoomCol + 1;
	
	if (!IsInsideGrid(NewRow, NewCol))
	{
		//edge of the map... if we have a hole on this side, plug it
		if (room->bDoorRight)
		{
			SpawnLocation = FVector(0, RoomSize / 2, 0.f);
			GetWorld()->SpawnActor<AActor>(DoorBlockerClass, SpawnLocation + RoomLocation, SpawnRotation);
		}
		return;
	}
	
	if (!CellIsOccupied(NewRow, NewCol))
	{
		//room below is not opened... and if WE have a bDoorRIGHT!! spawn a door!
		if (room->bDoorRight)
		{
			SpawnLocation = FVector(0, RoomSize / 2, 0.f);
			SpawnDoor(SpawnLocation + RoomLocation, RoomRow, RoomCol, EDoorDir::Right);
		}
		
	}else {
		//room right is already open... if they had a door LEFT, remove it / open it for free
		ARoom* Neighbour = GetRoomAtIndex(NewRow, NewCol);
		
		if (Neighbour->bDoorLeft)
		{
			RemoveDoor(NewRow, NewCol, EDoorDir::Left);
		}
		
		//ONLY ONE of us has a door so put a blocker
		if ((room->bDoorRight && !Neighbour->bDoorLeft) || (!room->bDoorRight && Neighbour->bDoorLeft))
		{
			SpawnLocation = FVector(0, RoomSize / 2, 0.f);
			GetWorld()->SpawnActor<AActor>(DoorBlockerClass, SpawnLocation + RoomLocation, SpawnRotation);
		}
		
	}
}

bool AForestGrid::SpawnDoor(FVector SpawnLocation, int DoorRow, int DoorCol, EDoorDir DoorDir)
{
	if (!DoorClass)
	{
		if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Orange, "DOOR CLASS IS NOT SET ON THE ROOM!!! SET IT");} 
		return false;
	}
	
	if (RoomArray.Num() <= 0)
	{
		if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Orange, "room array empty");}
		return false;
	}
	
	FRotator SpawnRotation(0.0f, 0.0f, 0.0f);
	ADoor* SpawnedDoor = GetWorld()->SpawnActor<ADoor>(DoorClass, SpawnLocation, SpawnRotation);
    
	if (!IsValid(SpawnedDoor))
	{
		if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, "the door we tried to spawn is NOTT VALID");} 
		return false;
	}
    
	SpawnedDoor->SetRow(DoorRow);
	SpawnedDoor->SetCol(DoorCol);
	SpawnedDoor->SetDir(DoorDir);
	

	TArray<TSubclassOf<ARoom>> Choices;

	EDoorDir OppositeDir = GetOppositeDir(DoorDir);
	
	//TODO FIX ... THIS IS KINDA BAD... It can easily infinite loop w bad room choices
	while (Choices.Num() < 3)
	{
		TSubclassOf<ARoom> RandomRoom = RoomArray[FMath::RandRange(0, RoomArray.Num() - 1)]; //tsubclassof = one of our room BPs
		
		if (RandomRoom.GetDefaultObject()->HasDoor(OppositeDir))
		{
			Choices.AddUnique(RandomRoom); //does nothing if its already in the list
		}
		
	}
	

	SpawnedDoor->SetRoomChoices(Choices);
	SpawnedDoor->OnDoorHeld.AddDynamic(this, &AForestGrid::HandleDoorHeld);

	CurrentSpawnedDoors.Add(SpawnedDoor); //keep track of every door we spawn

	return true;
	
}

void AForestGrid::RemoveDoor(int DoorRow, int DoorCol, EDoorDir DoorDir)
{
	//there wont be that many doors... i think this s okay for now
	for (int i = 0; i < CurrentSpawnedDoors.Num(); i++)
	{
		ADoor* Door = CurrentSpawnedDoors[i];
       
		if (Door->GetRow() == DoorRow && Door->GetCol() == DoorCol && Door->GetDir() == DoorDir)
		{
			Door->Destroy();
			CurrentSpawnedDoors.RemoveAt(i);
			return; //stop looping
		}
	}
}

EDoorDir AForestGrid::GetOppositeDir(EDoorDir Dir)
{
	switch (Dir)
	{
		
	case EDoorDir::Up:
		return EDoorDir::Down;

	case EDoorDir::Down:
		return EDoorDir::Up;

	case EDoorDir::Left:
		return EDoorDir::Right;

	case EDoorDir::Right:
		return EDoorDir::Left;

	default:
		return EDoorDir::Down;
		
		
	}
	
}


void AForestGrid::HandleDoorHeld(int32 r, int32 c, EDoorDir Dir, AActor* Interactor, const TArray<TSubclassOf<ARoom>>& Choices)
{
	if (RoomArray.Num() <= 0)
	{
		if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, "nothing inside the room array");}
		return;
	}
	
	int tempRow = r; //r,c is the room the DOOR is in... step one cell in the door's direction to get the empty cell we open
	int tempCol = c;
	
	//GO FORWARD ONE IN DIRECTION OF DOOR... add specific room logic here after, for now just random
	switch (Dir) {
	case EDoorDir::Up:
		tempRow++;
		break;
          
	case EDoorDir::Down:
		tempRow--;
		break;
          
	case EDoorDir::Left:
		tempCol--;
		break;
          
	case EDoorDir::Right:
		tempCol++;
		break;
	}
    //
	APlayerCharacter* Player = Cast<APlayerCharacter>(Interactor);

	if (!IsValid(Player)){ return; }

	if (IsValid(PickingPlayer)) //one picker at a time
	{
		if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, "someone is already picking a room");}
		return;
	}

	PickingPlayer = Player;
	PickRow = tempRow;
	PickCol = tempCol;
	PickChoices = Choices;

	if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Green, FString::Printf(TEXT("showing choices for cell %d, %d"), tempRow, tempCol));}

	Player->OnRoomPicked.AddUniqueDynamic(this, &AForestGrid::HandleRoomPicked); //unique so the same player doesnt glitch it
	Player->Client_ShowRoomChoicesUI(Choices, Dir); //only THIS player screen shows the cards
	
}

void AForestGrid::HandleRoomPicked(int index)
{
	if (!IsValid(PickingPlayer)) { return; }

	PickingPlayer = nullptr; //someone else can pick now
	
	if (index == -1) { return; } //player wants to exit selection
	
	if (!PickChoices.IsValidIndex(index))
	{
		if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, "bad card index"); }
		return;
	}
	
	AGameStateG206* GameState = GetWorld()->GetGameState<AGameStateG206>();
	if (!GameState)
	{
		if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, "game state does not exist"); }
		return;	
	}
	
	int RoomCost = PickChoices[index].GetDefaultObject()->DaylightCost;
	
	if (GameState->ChangeDaylight(-RoomCost))
	{
		OpenRoom(PickRow, PickCol, index);
	}else
	{
		if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, "not enough daylight"); }
	}
	
	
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


ARoom* AForestGrid::GetRoomAtIndex(int r, int c)
{
	return CurrentOpenedRooms[GetCellIndex(r, c)];
}

void AForestGrid::HandleLanternHeld(FVector RoomLocation)
{
	EscapeRoomLocation = RoomLocation;
	
	//if one lantern is held down thats good enough
	//destroy every lantern potentially spawned
	for (AEndLantern* l : CurrentSpawnedLanterns)
	{
		l->Destroy();
	}
	CurrentSpawnedLanterns.Empty();
	
	AGameStateG206* GameState = GetWorld()->GetGameState<AGameStateG206>();
	GameState->bEscaping = true;
	GameState->Multicast_StartEscape();
	
	//multicast the start escape then wait 3 seconds and END GAME!
	FTimerHandle Timer;
	GetWorldTimerManager().SetTimer(Timer, this, &AForestGrid::FinishEndSequence, 3.f, false);
	
}

void AForestGrid::FinishEndSequence()
{
	
	for (APlayerState* ps : GetWorld()->GetGameState()->PlayerArray)
	{
		
		if (!ps->GetPawn())
		{
			if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, "failed to teleport"); }
			continue;
		}
		if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Purple, "teleported player"); }
		ps->GetPawn()->TeleportTo(EscapeRoomLocation + PlayerSpawnOffset, FRotator::ZeroRotator);
	}
	
	for (ARoom* Room : CurrentOpenedRooms)
	{
		if (Room) //crashing
		{
			if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Purple, "spawned spider"); }
			GetWorld()->SpawnActor<AActor>(EndGameEnemyClass, Room->GetActorLocation() + EnemySpawnOffset, FRotator::ZeroRotator);
		}
	}
	
}
