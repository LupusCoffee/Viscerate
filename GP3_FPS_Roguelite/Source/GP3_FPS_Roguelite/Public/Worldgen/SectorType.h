#pragma once

#include "CoreMinimal.h"
#include "SectorType.generated.h"

UENUM(BlueprintType)
enum class ESectorType : uint8
{
	Unassigned UMETA(DisplayName = "Unassigned"),
	Entrance   UMETA(DisplayName = "Entrance"),
	Fight      UMETA(DisplayName="Fight"),
	Treasure   UMETA(DisplayName="Treasure"),
	Choice     UMETA(DisplayName="Choice"),
	Shop       UMETA(DisplayName="Shop"),
	Challenge  UMETA(DisplayName="Challenge"),
	Elite      UMETA(DisplayName="Elite"),
	Boss       UMETA(DisplayName="Boss"),
};
