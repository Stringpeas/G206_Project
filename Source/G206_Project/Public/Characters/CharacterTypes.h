// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues

#pragma once

#include "CoreMinimal.h"

UENUM(BlueprintType)
enum class ELifeState : uint8 {
	Healthy, //0
	Injured,
	Downed,
	Dead
};

UENUM(BlueprintType)
enum class EWeaponType : uint8 {
	Unarmed, //0
	Melee,
	Ranged
};