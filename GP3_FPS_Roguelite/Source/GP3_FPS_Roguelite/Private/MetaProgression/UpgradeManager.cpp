// Fill out your copyright notice in the Description page of Project Settings.


#include "MetaProgression/UpgradeManager.h"

#include "RogueliteGameInstance.h"
#include "MetaProgression/FUpgradeData.h"
#include "MetaProgression/RogueliteProgressionSave.h"

class URogueliteGameInstance;

void UUpgradeManager::Initialize(UDataTable* InUpgradeTable, URogueliteProgressionSave* InSaveGame, UGameInstance* OwningGI)
{
    if (!InUpgradeTable || !InSaveGame || !OwningGI)
    {
        UE_LOG(LogTemp, Error, TEXT("UpgradeManager::Initialize called with invalid params!"));
        return;
    }

    UpgradeDefinitionsTable = InUpgradeTable;
    SaveGameObject = InSaveGame;
    OwningGameInstance = OwningGI;

    // Copy runtime levels from SaveGame into our local map
    CurrentLevels = SaveGameObject->CurrentLevels;
}

const FUpgradeData* UUpgradeManager::GetUpgradeDataRow(EUpgradeType Stat) const
{
    if (!UpgradeDefinitionsTable) return nullptr;
    
    const UEnum* EnumPtr = StaticEnum<EUpgradeType>();
    if (!EnumPtr) return nullptr;

    FString FullEnumString = EnumPtr->GetNameStringByValue((int64)Stat); 

    return UpgradeDefinitionsTable->FindRow<FUpgradeData>(*FullEnumString, TEXT("GetUpgradeDataRow"));
}

bool UUpgradeManager::CanLevelUp(EUpgradeType StatToUpgrade, int32 PlayerBankedCoins) const
{
    const FUpgradeData* DataRow = GetUpgradeDataRow(StatToUpgrade);
    if (!DataRow)
    {
        UE_LOG(LogTemp, Warning, TEXT("CanLevelUp: No DataRow for %d"), (int)StatToUpgrade);
        return false;
    }

    // failsafe
    const int32 NumValues = DataRow->LevelValues.Num();
    const int32 NumCosts = DataRow->LevelCosts.Num();
    if (NumValues != NumCosts)
    {
        UE_LOG(LogTemp, Warning, TEXT("Data mismatch for %s: LevelValues.Num()=%d but LevelCosts.Num()=%d"),
            *UEnum::GetValueAsString(StatToUpgrade), NumValues, NumCosts);
        return false;
    }

    // “MaxLevel” = NumValues
    const int32 MaxLevel = NumValues;
    const int32 CurrentLevel = CurrentLevels.FindRef(StatToUpgrade);

    if (CurrentLevel >= MaxLevel)
    {
        return false; // Max level already reached
    }
    
    if (!DataRow->LevelCosts.IsValidIndex(CurrentLevel))
    {
        return false; // No purchase value in ere
    }

    const int32 Cost = DataRow->LevelCosts[CurrentLevel];
    return (PlayerBankedCoins >= Cost);
}

int32 UUpgradeManager::GetCostForNextLevel(EUpgradeType StatToUpgrade) const
{
    const FUpgradeData* DataRow = GetUpgradeDataRow(StatToUpgrade);
    if (!DataRow) return INT_MAX;

    const int32 NumValues = DataRow->LevelValues.Num();
    const int32 NumCosts = DataRow->LevelCosts.Num();
    if (NumValues != NumCosts)
    {
        UE_LOG(LogTemp, Warning, TEXT("GetCostForNextLevel: data mismatch for %s"), *UEnum::GetValueAsString(StatToUpgrade));
        return INT_MAX;
    }

    const int32 MaxLevel = NumValues;
    const int32 CurrentLevel = CurrentLevels.FindRef(StatToUpgrade);

    if (CurrentLevel >= MaxLevel)
    {
        return INT_MAX; // No next level
    }
    if (!DataRow->LevelCosts.IsValidIndex(CurrentLevel))
    {
        return INT_MAX;
    }
    return DataRow->LevelCosts[CurrentLevel];
}

int32 UUpgradeManager::GetCurrentLevel(EUpgradeType StatToUpgrade) const
{
    return CurrentLevels.FindRef(StatToUpgrade);
}

bool UUpgradeManager::IsAtMaxLevel(EUpgradeType StatToUpgrade) const
{
    const FUpgradeData* DataRow = GetUpgradeDataRow(StatToUpgrade);
    if (!DataRow) return true; // If no data, treat as maxed

    const int32 NumValues = DataRow->LevelValues.Num();
    const int32 NumCosts = DataRow->LevelCosts.Num();
    if (NumValues != NumCosts)
    {
        UE_LOG(LogTemp, Warning, TEXT("IsAtMaxLevel: data mismatch for %s"), *UEnum::GetValueAsString(StatToUpgrade));
        return true;
    }

    int32 CurrentLevel = CurrentLevels.FindRef(StatToUpgrade);
    return (CurrentLevel >= NumValues);
}

bool UUpgradeManager::LevelUp(EUpgradeType StatToUpgrade)
{
    // Cost is called BEFORE all this.

    
    const FUpgradeData* DataRow = GetUpgradeDataRow(StatToUpgrade);
    if (!DataRow)
    {
        UE_LOG(LogTemp, Warning, TEXT("LevelUp: No DataRow for %d"), (int)StatToUpgrade);
        return false;
    }

    const int32 NumValues = DataRow->LevelValues.Num();
    const int32 NumCosts = DataRow->LevelCosts.Num();
    if (NumValues != NumCosts)
    {
        UE_LOG(LogTemp, Warning, TEXT("LevelUp: data mismatch for %s"), *UEnum::GetValueAsString(StatToUpgrade));
        return false;
    }

    int32 CurrentLevel = CurrentLevels.FindRef(StatToUpgrade);
    if (CurrentLevel >= NumValues)
    {
        return false; // Already at max
    }
    
    CurrentLevel++;
    CurrentLevels.Add(StatToUpgrade, CurrentLevel);
    
    SaveGameObject->CurrentLevels.Add(StatToUpgrade, CurrentLevel);
    
    CommitSaveToDisk();

    return true;
}


float UUpgradeManager::GetCurrentModifierValue(EUpgradeType StatToUpgrade) const
{
    const FUpgradeData* DataRow = GetUpgradeDataRow(StatToUpgrade);
    if (!DataRow) return 0.0f;

    const int32 NumValues = DataRow->LevelValues.Num();
    const int32 NumCosts = DataRow->LevelCosts.Num();
    if (NumValues != NumCosts)
    {
        UE_LOG(LogTemp, Warning, TEXT("GetCurrentModifierValue: data mismatch for %s"), *UEnum::GetValueAsString(StatToUpgrade));
        return 0.0f;
    }

    int32 CurrentLevel = CurrentLevels.FindRef(StatToUpgrade);
    if (CurrentLevel <= 0)
    {
        return 0.0f;
    }
    
    const int32 Index = CurrentLevel - 1;
    if (!DataRow->LevelValues.IsValidIndex(Index))
    {
        return 0.0f;
    }
    return DataRow->LevelValues[Index];
}

void UUpgradeManager::CommitSaveToDisk() const
{
    if (!OwningGameInstance) return;

    URogueliteGameInstance* RGI = Cast<URogueliteGameInstance>(OwningGameInstance);
    if (!RGI)
    {
        UE_LOG(LogTemp, Warning, TEXT("CommitSaveToDisk: OwningGI is not URogueliteGameInstance"));
        return;
    }

    // We assume GameInstance has a function SaveProgressionToSlot()
    RGI->SaveProgressionToSlot();
}

void UUpgradeManager::SaveProgressionToDisk()
{
    // This is a public wrapper in case Blueprints want to force a save.
    CommitSaveToDisk();
}