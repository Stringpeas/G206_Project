// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues


#include "Forest/Room.h"
#include "Components/ChildActorComponent.h"

// Sets default values
ARoom::ARoom()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	Root = CreateDefaultSubobject<USceneComponent>("R");
	SetRootComponent(Root);
	
	PackedLevelActor = CreateDefaultSubobject<UChildActorComponent>("PLA");
	PackedLevelActor->SetupAttachment(GetRootComponent());
	
	bReplicates = true;
	//bAlwaysRelevant = true; our map is too small i dont think we need, but if rooms ever start disappearin... she might be the culprit
	
}

// Called when the game starts or when spawned
void ARoom::BeginPlay()
{
	Super::BeginPlay();
	
}


