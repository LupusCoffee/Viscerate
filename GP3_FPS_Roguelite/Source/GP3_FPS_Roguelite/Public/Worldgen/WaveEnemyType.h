#pragma once

#include "CoreMinimal.h"
#include "WaveEnemyType.generated.h"

UENUM(BlueprintType)
enum class EWaveEnemyType : uint8
{
	None		UMETA(DisplayName = "None"),
	Melee		UMETA(DisplayName = "Melee"),
	Ranged		UMETA(DisplayName = "Ranged")
	//Sprinter    UMETA(DisplayName = "Sprinter"),
};
//ENUM_RANGE_BY_FIRST_AND_LAST(EEnemyType, EEnemyType::None, EEnemyType::Ranged);
ENUM_RANGE_BY_FIRST_AND_LAST(EWaveEnemyType, EWaveEnemyType::Melee, EWaveEnemyType::Ranged);
