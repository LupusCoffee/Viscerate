#pragma once

#include "MathHelper.generated.h"

UENUM(BlueprintType)
enum ECalculationType : uint8
{
	Addition		= 0 UMETA(DisplayName = "Addition"),
	Subtraction		= 1 UMETA(DisplayName = "Subtraction"),
	Multiplication	= 2 UMETA(DisplayName = "Multiplication"),
	Division		= 3 UMETA(DisplayName = "Division")
};

float Calculate(float ValueA, float ValueB, ECalculationType CalculationType);
