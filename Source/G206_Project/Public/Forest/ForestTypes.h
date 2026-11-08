// G206 PROJECT: Aether Albert | Colin Wuthmann | Miguel Domingues

#pragma once

#include "CoreMinimal.h"

//okay i named this file character types but its gonna hold more things...
//its too late to rename it without me being scared of breaking something

UENUM(BlueprintType)
enum class EDoorDir : uint8 {
	Up,    //UP = THE RED ARROW = THE POSITIVE X DIRECTION IN UE
	Down,  //NEG X
	Left,  //NEG Y
	Right  //POS Y
};
