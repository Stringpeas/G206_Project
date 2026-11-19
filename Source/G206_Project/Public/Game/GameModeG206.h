// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameModeG206.generated.h"

/**
 * 
 */
UCLASS()
class G206_PROJECT_API AGameModeG206 : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	void RetryRun();
	void CheckForReset();
};
