// UpgradeData.h

#pragma once

#include "CoreMinimal.h"
#include "EUpgradeType.h"
#include "Engine/DataTable.h"
#include "FUpgradeData.generated.h"

enum class EUpgradeType : uint8;

USTRUCT(BlueprintType)
struct FUpgradeData : public FTableRowBase
{
	GENERATED_BODY()

	// Which stat this correlates to.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Upgrade")
	EUpgradeType UpgradeType = EUpgradeType::HP;
	
	// What value each level should have (total, not offset)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Upgrade")
	TArray<float> LevelValues;

	// Should be same length as level count.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Upgrade")
	TArray<int32> LevelCosts;
};
