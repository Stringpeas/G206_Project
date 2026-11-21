// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues


#include "Game/GameStateG206.h"
#include "Net/UnrealNetwork.h"

void AGameStateG206::BeginPlay()
{
	Super::BeginPlay();
	if (!HasAuthority()) { return; }
	
	Daylight = StartingDaylight;
	
	OnDaylightChanged.Broadcast(Daylight);
	
}

void AGameStateG206::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ThisClass, Daylight);
}

bool AGameStateG206::ChangeDaylight(int amount)
{
	if (!HasAuthority()) { return false; }
	
	if (Daylight + amount < 0) { return false; } //If current daylight is 2 and trying to -3 to open a room -> do nothing
	
	Daylight = Daylight + amount;
	
	OnDaylightChanged.Broadcast(Daylight); //host changed the value itself so she's gotta get a HUD update too
	
	return true;
}


void AGameStateG206::OnRep_Daylight()
{
	OnDaylightChanged.Broadcast(Daylight); //server gave a client her new value! so run this
}

void AGameStateG206::Multicast_StartEscape_Implementation()
{
	
	OnStartEscape();
	
}

void AGameStateG206::Multicast_Win_Implementation()
{
	OnWin();
}
