#pragma once
#include "CoreMinimal.h"
#include "FiringMode.generated.h"

UENUM(BlueprintType)
enum EFiringMode
{
	Primary = 0 UMETA(DisplayName = "Primary"),
	Alternate = 1 UMETA(DisplayName = "Alternate")
};