// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues

#pragma once

#include "CoreMinimal.h"

//okay i named this file character types but its gonna hold more things...
//its too late to rename it without me being scared of breaking something

UENUM(BlueprintType)
enum class ELifeState : uint8 {
	Healthy, //0
	Injured,
	Downed,
	Dead
};

UENUM(BlueprintType)
enum class EHoldType : uint8 {
	Default,
	Melee,
	Ranged,
	Throwable
};

UENUM(BlueprintType)
enum class EActionState : uint8 {
	Nothing,
	Busy,
};