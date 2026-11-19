// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues


#include "Game/GameModeG206.h"
#include "Engine/World.h"


#include "GameFramework/GameStateBase.h"
#include "GameFramework/PlayerState.h" //for all players in our game state
#include "Characters/PlayerCharacter.h"


void AGameModeG206::RetryRun()
{
	GetWorld()->ServerTravel("?Restart");
}

void AGameModeG206::CheckForReset()
{
	//apparently this is the best way to get all players? 
	//its either this or get all actors of class check if works TODO
	for (APlayerState* PlayerState : GameState->PlayerArray)
	{
		if (!IsValid(PlayerState)) { continue; } //can briefly be invalid when someone disconnects
		
		APlayerCharacter* Player = Cast<APlayerCharacter>(PlayerState->GetPawn());
		
		if (Player->GetLifeState() != ELifeState::Dead) { return; } //someones still alive
	}
	
	//if we made it here... everyone is dead
	RetryRun();
	
}
