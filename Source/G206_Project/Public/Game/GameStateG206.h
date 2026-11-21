// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "GameStateG206.generated.h"

/**
 * 
 */

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDaylightChanged, int32, NewDaylight);

UCLASS()
class G206_PROJECT_API AGameStateG206 : public AGameStateBase
{
	GENERATED_BODY()
	
private:
	
	UPROPERTY(EditDefaultsOnly)
	int StartingDaylight = 10;
	
	UPROPERTY(ReplicatedUsing = OnRep_Daylight)
	int Daylight = 10;
	
	
	
	
	UFUNCTION()
    void OnRep_Daylight();


protected:
	
	virtual void BeginPlay() override;
	
public:
	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
	UPROPERTY(BlueprintAssignable)
	FOnDaylightChanged OnDaylightChanged;
	
	UFUNCTION(BlueprintCallable)
	bool ChangeDaylight(int amount);
	
	UFUNCTION(BlueprintCallable)
	int GetDaylight() { return Daylight; }
	
	//===END GAME
	bool bEscaping = false;
	UFUNCTION(NetMulticast, Reliable)
	
	
	void Multicast_StartEscape();
	
	UFUNCTION(BlueprintImplementableEvent)
	void OnStartEscape();
	
	
	
	
	
	UFUNCTION(NetMulticast, Reliable)
	void Multicast_Win();
	
	UFUNCTION(BlueprintImplementableEvent)
	void OnWin();
	
};
