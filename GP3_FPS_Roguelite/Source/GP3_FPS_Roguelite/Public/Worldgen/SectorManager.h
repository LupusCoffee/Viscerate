// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Worldgen/WaveSystem.h"
#include "Worldgen/WaveData.h"
#include "Worldgen/EnemyWaveSpawnData.h"
#include "Worldgen/EnemyStarterModuleType.h"
#include "Worldgen/DungeonManager.h"
#include "SectorManager.generated.h"


// UWaveSystem;
//class UDungeonManager;
class AEnemyCharacterBase;
class AItemBase;

/*USTRUCT(BlueprintType)
struct FFixedEnemyWaves
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy Spawn Configuration")
	FEnemyWave Wave1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy Spawn Configuration")
	FEnemyWave Wave2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy Spawn Configuration")
	FEnemyWave Wave3;
};*/

/*USTRUCT(BlueprintType)
struct FSectorEnemySpawnData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Enemy Spawn Configuration")
	//TArray<FEnemyWave> Waves;
	FEnemyWaveSpawnData WaveSpawnData;

	int32 CurrentWave = 1;
	
	FSectorEnemySpawnData()
	{
		while (Waves.Num() < 3)
		{
			Waves.Add(FEnemyWave());
		}
	}
};*/

UCLASS()
class GP3_FPS_ROGUELITE_API ASectorManager : public AActor
{
	GENERATED_BODY()
protected:
	UPROPERTY()
	//bool SectorCleared = false;
	bool SectorCleared;
	
	UPROPERTY()
	TArray<AEnemyCharacterBase*> Enemies;
	
	UPROPERTY()
	TArray<AItemBase*> Items;

	//UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy Wave Spawn Data")
	//UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FEnemyWaveSpawnEntry EnemyWaveSpawnEntry;

	bool IsScalable = false;

	//int32 CurrentTotalEnemiesSpawned = 0;

	int32 CurrentWaveTotalNumberOfEnemies = 0;
	
public:	
	// Sets default values for this component's properties
	ASectorManager();
	virtual ~ASectorManager() override;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	//void SpawnNewEnemies();
	//void AddStarterModulesToEnemies(const TArray<EEnemyStarterModuleType>& EnemyStarterModuleTypes, int32 EnemyIndexToAddFrom);
	//void AddStarterModulesToEnemies(const TMap<EEnemyStarterModuleType, int32>& AllEnemyStarterModuleTypes, const int32 EnemyIndexToAddFrom);
	TArray<AEnemyCharacterBase*> AddStarterModulesToEnemies(const TMap<EEnemyStarterModuleType, int32>& AllEnemyStarterModuleTypes,
		const TArray<AEnemyCharacterBase*>& EnemiesToAddModules);
	UClass* GetModuleBlueprint(const EEnemyStarterModuleType EnemyStarterModuleType);

	UFUNCTION()
	void HandleEnemiesSpawned(const TArray<AEnemyCharacterBase*>& SpawnedEnemies);
	
	bool IsSectorCleared() const;

	bool AllWavesSpawned = false;
public:
	int32 GetNumberOfEnemies() const;
	int32 GetNumberOfItems() const;
	//int32 RemoveEnemy(AEnemyCharacterBase* Enemy);
	void RemoveEnemy(AEnemyCharacterBase* Enemy);
	void RemoveEnemyAt(const int32 Index);
	//int32 RemoveItem(AItemBase* Item);
	void RemoveItem(AItemBase* Item);
	void RemoveItemAt(const int32 Index);
	//TArray<AEnemyCharacterBase*> SpawnEnemies(UWaveSystem* WaveSystem, UDungeonManager* DungeonManager);
	void ClearSector();

	/*#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
	#endif*/
};
