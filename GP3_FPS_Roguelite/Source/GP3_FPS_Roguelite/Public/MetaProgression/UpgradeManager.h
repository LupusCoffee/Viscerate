// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "UpgradeManager.generated.h"

struct FUpgradeData;
enum class EUpgradeType : uint8;
/**
 * 
 */
UCLASS(BlueprintType)
class GP3_FPS_ROGUELITE_API UUpgradeManager : public UObject
{
	GENERATED_BODY()
public:
    // Setup
    UFUNCTION(BlueprintCallable, Category = "Upgrade")
    void Initialize(class UDataTable* InUpgradeTable, class URogueliteProgressionSave* InSaveGame, class UGameInstance* OwningGI);
    
    UFUNCTION(BlueprintCallable, Category = "Upgrade")
    bool CanLevelUp(EUpgradeType StatToUpgrade, int32 PlayerBankedCoins) const;
    
    UFUNCTION(BlueprintCallable, Category = "Upgrade")
    int32 GetCostForNextLevel(EUpgradeType StatToUpgrade) const;
    
    UFUNCTION(BlueprintCallable, Category = "Upgrade")
    int32 GetCurrentLevel(EUpgradeType StatToUpgrade) const;
    
    UFUNCTION(BlueprintCallable, Category = "Upgrade")
    bool IsAtMaxLevel(EUpgradeType StatToUpgrade) const;
    
    UFUNCTION(BlueprintCallable, Category = "Upgrade")
    bool LevelUp(EUpgradeType StatToUpgrade);

    // Get current meta bonus.
    UFUNCTION(BlueprintCallable, Category = "Upgrade")
    float GetCurrentModifierValue(EUpgradeType StatToUpgrade) const;
    
    UFUNCTION(BlueprintCallable, Category = "Upgrade")
    void SaveProgressionToDisk();

private:
    UPROPERTY()
    UDataTable* UpgradeDefinitionsTable = nullptr;

    // In-memory copy of current levels. Mirrors the SaveGame’s TMap.
    UPROPERTY()
    TMap<EUpgradeType, int32> CurrentLevels;

    // Pointer to in-memory SaveGame (for modification and saving)
    UPROPERTY()
    URogueliteProgressionSave* SaveGameObject = nullptr;
    
    UPROPERTY()
    UGameInstance* OwningGameInstance = nullptr;
    
    const FUpgradeData* GetUpgradeDataRow(EUpgradeType Stat) const;
    
    void CommitSaveToDisk() const;
};
