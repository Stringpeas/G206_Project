// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues


#include "Forest/Room.h"
#include "Components/ChildActorComponent.h"
#include "NiagaraComponent.h"
#include "Engine/Engine.h"

// Sets default values
ARoom::ARoom()
{
    // Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
    PrimaryActorTick.bCanEverTick = false;
    
    Root = CreateDefaultSubobject<USceneComponent>("R");
    Root->SetMobility(EComponentMobility::Static); //rooms are MOVING... WHAT the hell is going on
    SetRootComponent(Root);
    
    PackedLevelActor = CreateDefaultSubobject<UChildActorComponent>("PLA");
   PackedLevelActor->SetMobility(EComponentMobility::Static); //stop moving
    PackedLevelActor->SetupAttachment(GetRootComponent());
    
    RoomParticles = CreateDefaultSubobject<UNiagaraComponent>("RP");
    RoomParticles->SetupAttachment(GetRootComponent());
   
    bReplicates = true;
    //bAlwaysRelevant = true; our map is too small i dont think we need, but if rooms ever start disappearin... she might be the culprit
    
}

// Called when the game starts or when spawned
void ARoom::BeginPlay()
{
   Super::BeginPlay();
    
}

bool ARoom::SetUpRoom(int Row, int Col)
{
   RoomRow = Row;
   RoomCol = Col;
   
   return true;
}



bool ARoom::HasDoor(EDoorDir Dir)
{
   switch (Dir)
   {
   case EDoorDir::Up:
      return bDoorUp;
      
   case EDoorDir::Down:
      return bDoorDown;
      
   case EDoorDir::Left:
      return bDoorLeft;
      
   case EDoorDir::Right:
      return bDoorRight;
      
   default:
      return false;
   }
}

/*bool ARoom::SetUpRoom()
{
    if (!HasAuthority()) { return false; } //clients should not spawn doors
    
    //room location is the CENTRE of the room, so doors are half a room away
    FVector RoomLocation = GetActorLocation();
    FVector SpawnLocation(0.0f, 0.0f, 0.0f);
    
    if (bDoorUp)
    {
       SpawnLocation = FVector(RoomSize / 2, 0.f, 0.f);
       SpawnDoor(SpawnLocation + RoomLocation, SpawnRotation, EDoorDir::Up);
    }
    
    if (bDoorRight)
    {
       SpawnLocation = FVector(0.f, RoomSize / 2, 0.f);
       SpawnDoor(SpawnLocation + RoomLocation, SpawnRotation, EDoorDir::Right);
    }
    
    if (bDoorDown)
    {
       SpawnLocation = FVector(-RoomSize / 2, 0.f, 0.f);
       SpawnDoor(SpawnLocation + RoomLocation, SpawnRotation, EDoorDir::Down);
    }
    
    if (bDoorLeft)
    {
       SpawnLocation = FVector(0.f, -RoomSize / 2, 0.f);
       SpawnDoor(SpawnLocation + RoomLocation, SpawnRotation, EDoorDir::Left);
    }
    
    return true;
}
*/

/*bool ARoom::SpawnDoor(FVector SpawnLocation, FRotator SpawnRotation, EDoorDir DoorDir)
{
    if (!DoorClass)
    {
       if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Orange, "DOOR CLASS IS NOT SET ON THE ROOM!!! SET IT");} 
       return false;
    }
    
    ADoor* SpawnedDoor = GetWorld()->SpawnActor<ADoor>(DoorClass, SpawnLocation, SpawnRotation);
    
    if (!IsValid(SpawnedDoor))
    {
       if (GEngine){ GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, "the door we tried to spawn is NOTT VALID");} 
       return false;
    }
    
    //SpawnedDoor->SetupDoor(this, DoorDir);
    return true;
}*/