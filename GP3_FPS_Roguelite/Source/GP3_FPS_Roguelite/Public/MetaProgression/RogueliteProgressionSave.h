// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EUpgradeType.h"
#include "GameFramework/SaveGame.h"
#include "RogueliteProgressionSave.generated.h"

/**
 * 
 */
UCLASS()
class GP3_FPS_ROGUELITE_API URogueliteProgressionSave : public USaveGame
{
	GENERATED_BODY()
	
public:
	URogueliteProgressionSave()
	{
		// Each stat is level 0 by default.
		// We use healthpackrate because it is the last upgrade.
		// subbject to change!
		for (int32 i = 0; i < static_cast<int32>(EUpgradeType::HealthPackRate) + 1; ++i)
		{
			CurrentLevels.Add(static_cast<EUpgradeType>(i), 0);
		}

		BankedCoins = 0;
	}
	
	UPROPERTY(VisibleAnywhere, Category = "SaveData")
	TMap<EUpgradeType, int32> CurrentLevels;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "SaveData")
	int32 BankedCoins;
};
