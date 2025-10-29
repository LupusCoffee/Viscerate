// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DungeonManager.h"
#include "RogueliteGameInstance.h"
#include "Components/ActorComponent.h"
#include "NiagaraComponent.h"
#include "Engine/DataAsset.h"
#include "Worldgen/WaveData.h"
#include "Worldgen/WaveEnemyType.h"
#include "Worldgen/EnemySpawnScalingData.h"
#include "WaveSystem.generated.h"

class AEnemyCharacterBase;
class UNiagaraSystem;
class UNiagaraComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEnemiesSpawned, const TArray<AEnemyCharacterBase*>&, SpawnedEnemies);

//UCLASS(Blueprintable)
UCLASS(BlueprintType)
class GP3_FPS_ROGUELITE_API UWaveSystem : public UGameInstanceSubsystem
{
public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

private:
	GENERATED_BODY()

public:
	UWaveSystem();
	
	//void SetNewGameInstance();
	
	//FUNCTION(BlueprintCallable, Category="Spawn")
	/*TArray<AEnemyCharacterBase*> SpawnEnemies(const int32 Sector, const FEnemyWave& EnemyWave,
		const TMap<EWaveEnemyType, FCurrentEnemySpawnScalingData> CurrentEnemySpawnScaling) const;*/
	void SpawnEnemies(const int32 Sector, const FEnemyWave& EnemyWave, const TMap<EWaveEnemyType,
		FCurrentEnemySpawnScalingData> CurrentEnemySpawnScaling);
	
	//TArray<AEnemyCharacterBase*> SpawnEnemies(const int32 Sector, const FEnemyWave& EnemyWave) const;
	void SpawnEnemies(const int32 Sector, const FEnemyWave& EnemyWave);
	
	//FEnemyWave EnemyWave;

	UPROPERTY()
	TArray<AActor*> OrderedEnemySpawnPoints;

	UPROPERTY()
	TArray<TSubclassOf<AEnemyCharacterBase>> OrderedEnemiesToSpawn;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Delay Configuration")
	float DelayTimeForSpawn = 4.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Delay Configuration")
	float DelayTimeForPortal = 1.0f;
	
	UFUNCTION()
	void HandleDelayedSpawn();

	void OnAllEnemiesSpawned();

	UPROPERTY(BlueprintAssignable)
	FOnEnemiesSpawned OnEnemiesSpawned;

	//bool IsSpawning = false;

protected:
	/*UPROPERTY()
	URogueliteGameInstance* Instance;*/

	TSubclassOf<AEnemyCharacterBase> GetEnemyBlueprint(const EWaveEnemyType EnemyType) const;

	//UFUNCTION(BlueprintCallable, Category="Wave System")
	/*TMap<int32, int32> AssignNumberOfEnemiesToSpawn(const int32 EnemiesToSpawn,
		const int32 EnemyTypes, const int32 Min, const int32 Max) const;*/

	//UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Wave System")
	//int32 CurrentWave;

	//void FinishSpawningEnemies(); //Actually spawns enemies
	
	void SpawnPortal(AActor* SpawnPoint);

	int32 CurrentNumberOfEnemiesSpawned = 0;
	
	int32 TotalNumberOfEnemiesToSpawn = 0;

	// local pointers
	UPROPERTY()
	UNiagaraSystem* m_SpawnPortalEffect;
	
	UPROPERTY()
	TSubclassOf<AEnemyCharacterBase> m_RangedEnemy;

	UPROPERTY()
	TSubclassOf<AEnemyCharacterBase> m_MeleeEnemy;
};