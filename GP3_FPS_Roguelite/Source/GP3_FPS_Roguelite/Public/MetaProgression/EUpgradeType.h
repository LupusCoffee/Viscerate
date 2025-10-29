// EUpgradeType.h

#pragma once

#include "CoreMinimal.h"
#include "EUpgradeType.generated.h"

// ALL THE STATS THAT CAN BE MODIFIED THROUGH META PROGRESSION.

UENUM(BlueprintType)
enum class EUpgradeType : uint8
{
	HP             UMETA(DisplayName = "Maximum Health"),
	MoveSpeed      UMETA(DisplayName = "Movement Speed"),
	DashDistance   UMETA(DisplayName = "Dash Distance"),
	DashCooldown   UMETA(DisplayName = "Dash Cooldown"),
	MeleeDamage       UMETA(DisplayName = "Melee Damage"),
	InRunDropRate  UMETA(DisplayName = "Biomass Droprate"),
	OutRunDropRate  UMETA(DisplayName = "Gene Fragment Droprate"),
	HealthPackRate UMETA(DisplayName = "Health Pack Spawn Rate"),

	// TODO - Add more.
};
