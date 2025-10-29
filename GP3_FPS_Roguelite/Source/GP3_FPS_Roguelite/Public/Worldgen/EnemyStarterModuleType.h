#pragma once

#include "CoreMinimal.h"
#include "EnemyStarterModuleType.generated.h"

UENUM(BlueprintType)
enum class EEnemyStarterModuleType : uint8
{
	None			UMETA(DisplayName = "None"),
	HP				UMETA(DisplayName = "HP"),
	Poise_Bar		UMETA(DisplayName = "Poise Bar"),
	Atk_Speed		UMETA(DisplayName = "Atk Speed"),
	Move_Speed		UMETA(DisplayName = "Move Speed"),
	DMG				UMETA(DisplayName = "DMG")
};
//ENUM_RANGE_BY_FIRST_AND_LAST(EEnemyStarterModuleType, EEnemyStarterModuleType::HP, EEnemyStarterModuleType::DMG);
ENUM_RANGE_BY_FIRST_AND_LAST(EEnemyStarterModuleType, EEnemyStarterModuleType::None, EEnemyStarterModuleType::DMG);
