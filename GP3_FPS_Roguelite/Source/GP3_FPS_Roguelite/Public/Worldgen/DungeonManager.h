// DungeonManager.h
#pragma once

#include "CoreMinimal.h"
#include "RogueliteGameInstance.h"
#include "Enemies/EnemyCharacterBase.h"
#include "Worldgen/EnemySpawnScalingData.h"
#include "Worldgen/SectorType.h"
#include "Worldgen/WaveEnemyType.h"
#include "Worldgen/EnemyStarterModuleType.h"
#include "Worldgen/WaveData.h"
#include "Engine/DataAsset.h"
#include "RE_CPP_Grid/InventoryComponent.h"
#include "RE_CPP_Grid/ItemBase.h"
#include "DungeonManager.generated.h"

class USector;
class ADoor;

UCLASS(Blueprintable)
class GP3_FPS_ROGUELITE_API UDungeonManager : public UGameInstanceSubsystem
{
public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

private:
	GENERATED_BODY()

public:
	UDungeonManager();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dungeon")
	int32 Seed = 1;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dungeon")
	int32 CurrentSector = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Dungeon")
	int32 CurrentWaveEntryIndex = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Enemy Spawn Scaling")
	TSet<FEnemySpawnScalingEntry> EnemySpawnScalingEntries;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Enemy Spawn Scaling")
	TMap<EWaveEnemyType, FCurrentEnemySpawnScalingData> CurrentEnemySpawnScaling;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Enemy Modules")
	TMap<EEnemyStarterModuleType, int32> AllEnemyStarterModuleTypes;

	/*UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Enemy Spawn Scaling")
	TMap<TSubclassOf<AEnemyCharacterBase>, int32> CurrentAdditionalEnemySpawns;*/
	
	UFUNCTION(BlueprintCallable, Category="Dungeon")
	void StartNewRun();

	void AddEnemyStarterModule(const EEnemyStarterModuleType EnemyStarterModuleType);
	void RemoveEnemyStarterModule(const EEnemyStarterModuleType EnemyStarterModuleType);
	void ClearEnemyStarterModule();

	UFUNCTION(BlueprintCallable, Category="Dungeon")
	void SpawnNewSector(ESectorType Type);
	void FindDoors();

	// Stores what coordinates each module should occupy.
	struct FModuleBackup
	{
		UModule* Module; // what module to add to the array
		TArray<FIntPoint> Position; // what gridpos coords to associate with this module
	};

	TArray<FItemPosition> InventoryBackup;

	void SaveModulesBackup();
	TArray<FItemPosition> RestoreModulesBackup();

	UModule* MakeModulePersistent(TSubclassOf<UModule> ItemToAdd);

	UPROPERTY()
	TArray<UModule*> PlayerEquippedModules;

	float GetHealthBackup();

	ESectorType GetCurrentSectorType();

	UFUNCTION(BlueprintCallable, Category="Dungeon")
	void UpdateMetaProgressionData();
	
	UFUNCTION(BlueprintCallable, Category="Dungeon")
	float GetScaledCoinRate();
	UFUNCTION(BlueprintCallable, Category="Dungeon")
	float GetScaledMetaCoinRate();
	UFUNCTION(BlueprintCallable, Category="Dungeon")
	float GetScaledHealthPackRate();
protected:
	FRandomStream RNG;
	
	TSoftObjectPtr<UWorld> PickRandomLevelAsset(ESectorType Type);
	
	UPROPERTY()
	TArray<ADoor*> AvailableDoors;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dungeon")
	int32 NumberOfExits = 3;

	UPROPERTY()
	int32 PreviousLevelIndex = 0;
	UPROPERTY()
	bool HasEnteredFightRoomBefore = false; //remember to reset after death and different SectorType than Fight

	UPROPERTY()
	URogueliteGameInstance* Instance;

	ESectorType PickSectorTypeForCurrentStep() const;

	float BackedUpHealth = 200;

	ESectorType CurrentSectorType;

	// Meta Progression
	float BaseCoinDropRate = 0.25f;
	float BaseMetaCoinDropRate = 0.05f;
	float BaseHealthPackDropRate = 0.1f;

	float ScaledCoinRate = 0;
	float ScaledMetaCoinRate = 0;
	float ScaledHealthPackRate = 0;
public:
	void AssignExits();

	void ChangeCurrentEnemySpawnIncrement(const FEnemySpawnScalingEntry& Entry);

	//void UpdateAdditionalEnemySpawns(const FEnemyWave& Wave);
	void UpdateAdditionalEnemySpawns();

	void AddNewCurrentEnemySpawnScaling(const EWaveEnemyType EnemyType,
		const FCurrentEnemySpawnScalingData EnemySpawnScalingData);
	
	void RemoveCurrentEnemySpawnScaling(const EWaveEnemyType EnemyType);

	/*void AddNewCurrentEnemySpawnScaling(const TSubclassOf<AEnemyCharacterBase>& EnemyBlueprint,
		const FCurrentEnemySpawnScalingData EnemySpawnScalingData);
	
	void RemoveCurrentEnemySpawnScaling(const TSubclassOf<AEnemyCharacterBase>& EnemyBlueprint);*/
};
