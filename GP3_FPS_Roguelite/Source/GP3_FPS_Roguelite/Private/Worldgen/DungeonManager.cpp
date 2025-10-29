// DungeonManager.cpp
#include "Worldgen/DungeonManager.h"
#include "PlayerCharacter.h"
#include "Worldgen/Sector.h"
#include "Kismet/GameplayStatics.h"
#include "MetaProgression/EUpgradeType.h"
#include "MetaProgression/UpgradeManager.h"
#include "Worldgen/Door.h"
#include "Worldgen/SectorCategory.h"
#include "Worldgen/EnemyStarterModuleType.h"
#include "StatModifierSystem/Module.h"
#include "Subsystems/GunManagerSubSystem.h"
#include "Worldgen/SectorType.h"

void UDungeonManager::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
    
    Seed = FMath::RandRange(0, 1000);
    RNG.Initialize(Seed);
    AllEnemyStarterModuleTypes.Empty();
    AllEnemyStarterModuleTypes.Add(EEnemyStarterModuleType::HP,         0);
    AllEnemyStarterModuleTypes.Add(EEnemyStarterModuleType::Poise_Bar,  0);
    AllEnemyStarterModuleTypes.Add(EEnemyStarterModuleType::Atk_Speed,  0);
    AllEnemyStarterModuleTypes.Add(EEnemyStarterModuleType::Move_Speed, 0);
    AllEnemyStarterModuleTypes.Add(EEnemyStarterModuleType::DMG,        0);

    if (GetGameInstance())
    {
        Instance = Cast<URogueliteGameInstance>(GetGameInstance());
    }

    if (Instance->EnemySpawnScalingData)
    {
        if (Instance->EnemySpawnScalingData->EnemySpawnScalingEntries.Num() == 0)
        {
            UE_LOG(LogTemp, Warning, TEXT("No scaling entries found!"));
        }
        else
        {
            for (const FEnemySpawnScalingEntry Entry : Instance->EnemySpawnScalingData->EnemySpawnScalingEntries)
            {
                UE_LOG(LogTemp, Warning, TEXT("Enemy Increase:%d"), Entry.EnemyIncreasePerSector);
            }
            EnemySpawnScalingEntries = Instance->EnemySpawnScalingData->EnemySpawnScalingEntries;
            CurrentEnemySpawnScaling = Instance->EnemySpawnScalingData->CurrentEnemySpawnScaling;
        }
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("EnemySpawnScalingData nullptr!"));
    }
}

UDungeonManager::UDungeonManager()
{
    // nothing fancy here
}

void UDungeonManager::StartNewRun()
{
    APlayerCharacter* PlayerChar = Cast<APlayerCharacter>(GetWorld()->GetFirstPlayerController()->GetPawn());

    if (!PlayerChar)
    {
        UE_LOG(LogTemp, Log, TEXT("NO player exists"));
        return;
    }

    PlayerChar->MaximiseHealth();
    BackedUpHealth = PlayerChar->GetCurrentHealth();

    UpdateMetaProgressionData();
    
    CurrentWaveEntryIndex = 0;
    ClearEnemyStarterModule();

    HasEnteredFightRoomBefore = false;
    
    if (GetGameInstance())
    {
        Instance = Cast<URogueliteGameInstance>(GetGameInstance());
    }
    
    if (!Instance->SectorConfig)
    {
        UE_LOG(LogTemp, Error, TEXT("SectorConfig DataAsset not set on DungeonManager!"));
        return;
    }

    Instance->ResetInGameCurrency();
	Instance->ResetModuleAvailability();
	Instance->GetSubsystem<UGunManagerSubSystem>()->ResetToDefaultWeapon();

    if (!Instance->EnemySpawnScalingData)
    {
        UE_LOG(LogTemp, Error, TEXT("EnemySpawnScalingData DataAsset not set on DungeonManager!"));
        return;
    }

    if (Instance->EnemySpawnScalingData->EnemySpawnScalingEntries.Num() > 0)
    {
        EnemySpawnScalingEntries = Instance->EnemySpawnScalingData->EnemySpawnScalingEntries;
        CurrentEnemySpawnScaling = Instance->EnemySpawnScalingData->CurrentEnemySpawnScaling;
    }

    Seed = FMath::RandRange(0, 1000);
    RNG.Initialize(Seed);
    
    CurrentSector = 0;

    PlayerEquippedModules.Empty();
    InventoryBackup.Empty();
}

void UDungeonManager::AddEnemyStarterModule(const EEnemyStarterModuleType EnemyStarterModuleType)
{
    AllEnemyStarterModuleTypes.FindOrAdd(EnemyStarterModuleType, 0);
    
    if (AllEnemyStarterModuleTypes.Contains(EnemyStarterModuleType))
        AllEnemyStarterModuleTypes[EnemyStarterModuleType]++;
}

void UDungeonManager::RemoveEnemyStarterModule(const EEnemyStarterModuleType EnemyStarterModuleType)
{
    AllEnemyStarterModuleTypes.FindOrAdd(EnemyStarterModuleType, 0);

    if (AllEnemyStarterModuleTypes.Contains(EnemyStarterModuleType))
    {
        if (AllEnemyStarterModuleTypes[EnemyStarterModuleType] > 0)
        {
            AllEnemyStarterModuleTypes[EnemyStarterModuleType]--;
        }  
    }
}

void UDungeonManager::ClearEnemyStarterModule()
{
    AllEnemyStarterModuleTypes.Empty();
}

void UDungeonManager::SaveModulesBackup()
{
    APlayerCharacter* PlayerChar = Cast<APlayerCharacter>(GetWorld()->GetFirstPlayerController()->GetPawn());

    if (!PlayerChar)
    {
        UE_LOG(LogTemp, Log, TEXT("NO player exists"));
        return;
    }

    BackedUpHealth = PlayerChar->GetCurrentHealth();
    
    // Step 1: Backup inventory
    InventoryBackup.Empty();
    InventoryBackup = PlayerChar->GetInventoryBackup();

    // Step 2: Collect modules that are actually equipped
    TSet<UModule*> EquippedModulesInInventory;
    for (const FItemPosition& Item : InventoryBackup)
    {
        if (Item.Item)
        {
            EquippedModulesInInventory.Add(Item.Item);
        }
    }

    // Step 3: Deactivate all modules and remove unequipped ones
    ARoguelikeGameState* GameState = Cast<ARoguelikeGameState>(GetWorld()->GetGameState());

    for (int32 i = PlayerEquippedModules.Num() - 1; i >= 0; --i)
    {
        UModule* Module = PlayerEquippedModules[i];
        if (!Module) continue;

        // Always deactivate
        Module->DectivateModule();
        Module->isActivated = false; // optional, depending on your use

        // Remove modules not in inventory
        if (!EquippedModulesInInventory.Contains(Module))
        {
            PlayerEquippedModules.RemoveAt(i);
        }
    }

    UE_LOG(LogTemp, Log, TEXT("Saved this many modules: %d"), InventoryBackup.Num());
}



TArray<FItemPosition> UDungeonManager::RestoreModulesBackup()
{
    APlayerCharacter* PlayerChar = Cast<APlayerCharacter>(GetWorld()->GetFirstPlayerController()->GetPawn());
    if (PlayerChar)
    {
        for (UModule* Mod : PlayerEquippedModules)
        {
            if (Mod->isActivated == false)
                Mod->ActivateModule(PlayerChar, Cast<ARoguelikeGameState>(GetWorld()->GetGameState()));
        }
    }

    PlayerChar->SetCurrentHealth(BackedUpHealth);
    
    UE_LOG(LogTemp, Log, TEXT("Loading this many modules %d"), InventoryBackup.Num());
    return InventoryBackup;
}

UModule* UDungeonManager::MakeModulePersistent(TSubclassOf<UModule> ItemToAdd)
{
    //ItemToAdd.GetDefaultObject()->GetModuleName();
    UModule* Module = NewObject<UModule>(this, ItemToAdd);
    
    PlayerEquippedModules.Add(Module);

    return Module;
}

TSoftObjectPtr<UWorld> UDungeonManager::PickRandomLevelAsset(ESectorType Type)
{
    const FSectorCategory* Cat = nullptr;
    if (Instance && Instance->SectorConfig)
    {
        Cat = Instance->SectorConfig->SectorMap.Find(Type);

        if (!Cat || Cat->Levels.Num() == 0)
        {
            return nullptr;
        }

        /*TArray<int32> ValidLevelIndexes;
        for (int Level = 0; Level < Cat->Levels.Num(); Level++)
        {
            ValidLevelIndexes.Add(Level);
        }*/
        
        /*if (Type == ESectorType::Fight && HasEnteredFightRoomBefore && Cat->Levels.Num() > 1)
        {
            ValidLevelIndexes.RemoveAt(PreviousLevelIndex);
        }*/
        /*UE_LOG(LogTemp, Warning, TEXT("Number of Valid Levels: %d"), ValidLevelIndexes.Num());

        for (int Index = 0; Index < ValidLevelIndexes.Num(); Index++)
        {
            UE_LOG(LogTemp, Warning, TEXT("Valid Level index available: %d"), ValidLevelIndexes[Index]);
        }

        if (ValidLevelIndexes.Num() == 0)
        {
            // Fallback: only choice is to use the same level again
            ValidLevelIndexes.Add(PreviousLevelIndex);
        }*/

        int32 Idx = RNG.RandRange(0, Cat->Levels.Num() - 1);
        //int32 Idx = RNG.RandRange(0, ValidLevelIndexes.Num() - 1);
        //int32 SelectedIndex = ValidLevelIndexes[Idx];
        /*if (Type == ESectorType::Fight)
        {
            HasEnteredFightRoomBefore = true;
            //PreviousLevelIndex = ValidLevelIndexes[Idx];
            PreviousLevelIndex = SelectedIndex;
        }
        else
        {
            HasEnteredFightRoomBefore = false;
        }
        UE_LOG(LogTemp, Warning, TEXT("Choosing Valid Level: %d"), SelectedIndex)

        if (!Cat->Levels[SelectedIndex].IsValid())
        {
            UE_LOG(LogTemp, Error, TEXT("Selected level is not valid!"));
        }*/
        return Cat->Levels[Idx];
        //return Cat->Levels[SelectedIndex];
    }
    return nullptr;
}

ESectorType UDungeonManager::PickSectorTypeForCurrentStep() const
{
    if (!Instance || !Instance->SectorConfig)
    {
        UE_LOG(LogTemp, Warning, TEXT("No SectorConfig; defaulting to Entrance"));
        return ESectorType::Entrance;
    }

    const int32 NumTables = Instance->SectorConfig->SectorTables.Num();
    if (NumTables == 0)
    {
        UE_LOG(LogTemp, Warning, TEXT("SectorConfig has no tables; defaulting to Entrance"));
        return ESectorType::Entrance;
    }
    
    const int32 TableIdx = FMath::Clamp(CurrentSector - 1, 0, NumTables - 1);
    const FSectorTable& Table = Instance->SectorConfig->SectorTables[TableIdx];

    if (Table.LegalCategories.Num() == 0)
    {
        UE_LOG(LogTemp, Warning,
               TEXT("SectorTable[%d] has no legal categories; defaulting to Unassigned"),
               TableIdx);
        return ESectorType::Unassigned;
    }

    const int32 RandomIdx = RNG.RandRange(0, Table.LegalCategories.Num() - 1);
    return Table.LegalCategories[RandomIdx];
}

void UDungeonManager::SpawnNewSector(ESectorType Type)
{
    if (Type == ESectorType::Entrance)
    {
        Seed = rand() % 100000;
        UE_LOG(LogTemp, Warning, TEXT("Spawning new sector, seed:%d"), Seed);
        StartNewRun();
    }

    CurrentSectorType = Type;
    
    TSoftObjectPtr<UWorld> SoftLevel = PickRandomLevelAsset(Type);
    if (!SoftLevel.IsValid())
    {
        SoftLevel.LoadSynchronous();
    }

    UWorld* LevelWorld = SoftLevel.Get();
    if (LevelWorld)
    {
        const FString PackageName = LevelWorld->GetOutermost()->GetName();
        UGameplayStatics::OpenLevel(this, FName(*PackageName));
        CurrentSector++;

        if (CurrentSectorType == ESectorType::Fight)
        {
            CurrentWaveEntryIndex++;
        }
    }
    /*if (SoftLevel.IsValid())
    {
        //const FString PackageName = LevelWorld->GetOutermost()->GetName();
        FName LevelName = FName(*SoftLevel.GetAssetName());
        //UGameplayStatics::OpenLevel(this, FName(*PackageName));
        UGameplayStatics::OpenLevel(this, LevelName);
        CurrentSector++;

        if (CurrentSectorType == ESectorType::Fight)
        {
            CurrentWaveEntryIndex++;
        }
    }*/
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("Failed to load sector for type %d"), int32(Type));
    }
}

void UDungeonManager::FindDoors()
{
    AvailableDoors.Empty();
    TArray<AActor*> Found;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), ADoor::StaticClass(), Found);

    for (AActor* A : Found)
    {
        if (ADoor* D = Cast<ADoor>(A))
        {
            AvailableDoors.Add(D);

            // Set default address as unassigned
            D->SetTargetAddress(ESectorType::Unassigned);
        }
    }

    if (GetCurrentSectorType() == ESectorType::Entrance ||
        GetCurrentSectorType() == ESectorType::Shop ||
        GetCurrentSectorType() == ESectorType::Elite ||
        GetCurrentSectorType() == ESectorType::Boss)
    {
        return;
    }

    if (AvailableDoors.Num() > 0 && CurrentSector != 0)
    {
        // Remove the entrance
        const int32 EntranceIdx = RNG.RandRange(0, AvailableDoors.Num() - 1);
        
        if (ADoor* D = AvailableDoors[EntranceIdx]) {
            const FVector DoorPosition = D->GetActorLocation();
            const FVector Offset = D->GetActorForwardVector() * 200.0f;
            const FVector NewPlayerPosition = DoorPosition + Offset;
            const FRotator NewPlayerRotation = D->GetActorRotation();
            GetWorld()->GetFirstPlayerController()->GetPawn()->SetActorLocation(NewPlayerPosition);
            GetWorld()->GetFirstPlayerController()->SetControlRotation(NewPlayerRotation);
            GetWorld()->GetFirstPlayerController()->GetPawn()->SetActorRotation(NewPlayerRotation);
        }

        if (AvailableDoors.Num() > NumberOfExits)
        {
            AvailableDoors[EntranceIdx]->Destroy();
            AvailableDoors.RemoveAt(EntranceIdx);
        }
    }

    int32 DoorsDestroyed = 0;
    UE_LOG(LogTemp, Warning, TEXT("Number of doors: %d"), AvailableDoors.Num());
    for (int32 DoorIndex = 0; DoorIndex < AvailableDoors.Num() && DoorsDestroyed < AvailableDoors.Num()-NumberOfExits; DoorIndex++)
    {
        //if (AvailableDoors[DoorIndex] && !AvailableDoors[DoorIndex]->IsPendingKillPending())
        if (IsValid(AvailableDoors[DoorIndex]))
        {
            AvailableDoors[DoorIndex]->Destroy();
            DoorsDestroyed++;

            AvailableDoors.RemoveAt(DoorIndex);
            DoorIndex--;
            UE_LOG(LogTemp, Warning, TEXT("Number of doors: %d"), AvailableDoors.Num());
        }
    }
    
    //AssignExits(); <- Deprecated, used when room is cleared instead.
}

void UDungeonManager::AssignExits()
{
    TArray AllModuleTypes = {
        EEnemyStarterModuleType::HP,
        EEnemyStarterModuleType::Poise_Bar,
        EEnemyStarterModuleType::Atk_Speed,
        EEnemyStarterModuleType::Move_Speed,
        EEnemyStarterModuleType::DMG
    };
    
    for (int32 i = 0; i < NumberOfExits && AvailableDoors.Num() > 0; ++i)
    {
        int32 DoorIdx = RNG.RandRange(0, AvailableDoors.Num() - 1);
        ADoor* Door = AvailableDoors[DoorIdx];
        AvailableDoors.RemoveAt(DoorIdx);
        
        ESectorType NextType = PickSectorTypeForCurrentStep();
        
        if (Door) {
            if (NextType != ESectorType::Fight)
            {
                Door->SetTargetAddress(NextType);
            }
            else
            {
                if (AllModuleTypes.Num() > 0)
                {
                    const int32 Index = FMath::RandRange(0, AllModuleTypes.Num() - 1);
                    Door->SetTargetAddressAsFightRoom(AllModuleTypes[Index]);
                    AllModuleTypes.RemoveAt(Index);
                }
                else
                {
                    UE_LOG(LogTemp, Warning, TEXT("All Module Types have been used."));
                    Door->SetTargetAddressAsFightRoom(EEnemyStarterModuleType::None);
                }
            }
            Door->SectorCleared = true;
        }
    }
    
    AvailableDoors.Empty();
}

void UDungeonManager::ChangeCurrentEnemySpawnIncrement(const FEnemySpawnScalingEntry& Entry)
{
    if (EnemySpawnScalingEntries.Num() > 0 && CurrentSector >= Entry.SectorToChangeInAndOnwards)
    {
        //for (int Index = 0; Index < CurrentEnemySpawnScaling.Num(); Index++)
        for (const TPair<EWaveEnemyType, FCurrentEnemySpawnScalingData>& ScalingEntry : CurrentEnemySpawnScaling)
        {
            if (ScalingEntry.Key == Entry.EnemyType)
            {
                CurrentEnemySpawnScaling[ScalingEntry.Key].CurrentEnemyIncrease = Entry.EnemyIncreasePerSector;
                CurrentEnemySpawnScaling[ScalingEntry.Key].SectorThisWasChanged = CurrentSector;
                //CurrentEnemySpawnScaling[ScalingEntry.Key].CurrentTotalAdditionalEnemySpawns += Entry.EnemyIncreasePerSector;//<----------------------
                
                /*UE_LOG(LogTemp, Warning, TEXT("DM: [%d] [%d]."), CurrentEnemySpawnScaling[ScalingEntry.Key].CurrentEnemyIncrease,
                    CurrentEnemySpawnScaling[ScalingEntry.Key].SectorThisWasChanged);*/
                EnemySpawnScalingEntries.Remove(Entry);
                break;
            }
        }
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("Current Sector[%d] is less than the Entry's Sector for change[%d]"),
            CurrentSector, Entry.SectorToChangeInAndOnwards);
    }
}

//void UDungeonManager::UpdateAdditionalEnemySpawns(const FEnemyWave& Wave)
void UDungeonManager::UpdateAdditionalEnemySpawns()
{
    //for (const auto [EnemyBlueprint, NumberToSpawn] : Wave.EnemyWaveEntries)
    for (const TPair<EWaveEnemyType, FCurrentEnemySpawnScalingData>& ScalingEntry : CurrentEnemySpawnScaling)
    {
        //CurrentEnemySpawnScaling[EnemyBlueprint].CurrentTotalAdditionalEnemySpawns += NumberToSpawn;
        CurrentEnemySpawnScaling[ScalingEntry.Key].CurrentTotalAdditionalEnemySpawns += CurrentEnemySpawnScaling[ScalingEntry.Key].CurrentEnemyIncrease;
    }
}

void UDungeonManager::AddNewCurrentEnemySpawnScaling(const EWaveEnemyType EnemyType,
                                                     const FCurrentEnemySpawnScalingData EnemySpawnScalingData)
{
    CurrentEnemySpawnScaling.Add(EnemyType, EnemySpawnScalingData);
}

void UDungeonManager::RemoveCurrentEnemySpawnScaling(const EWaveEnemyType EnemyType)
{
    CurrentEnemySpawnScaling.Remove(EnemyType);
}

float UDungeonManager::GetHealthBackup()
{
    return BackedUpHealth;
}

ESectorType UDungeonManager::GetCurrentSectorType()
{
    return CurrentSectorType;
}

void UDungeonManager::UpdateMetaProgressionData()
{
    URogueliteGameInstance* RGI = Cast<URogueliteGameInstance>(GetGameInstance());
    if (!RGI) return;

    UUpgradeManager* UM = RGI->GetUpgradeManager();
    if (!UM) return;

    ScaledCoinRate = BaseCoinDropRate * (1 + UM->GetCurrentModifierValue(EUpgradeType::InRunDropRate));
    ScaledMetaCoinRate = BaseMetaCoinDropRate * (1 + UM->GetCurrentModifierValue(EUpgradeType::OutRunDropRate));
    ScaledHealthPackRate = BaseHealthPackDropRate * (1 + UM->GetCurrentModifierValue(EUpgradeType::HealthPackRate));
}

float UDungeonManager::GetScaledCoinRate()
{
    return ScaledCoinRate;
}

float UDungeonManager::GetScaledMetaCoinRate()
{
    return ScaledMetaCoinRate;
}

float UDungeonManager::GetScaledHealthPackRate()
{
    return ScaledHealthPackRate;
}


