#pragma once

#include "CoreMinimal.h"
#include "Enemies/EnemyCharacterBase.h"
#include "Worldgen/WaveEnemyType.h"
#include "Worldgen/WaveData.h"
#include "EnemyWaveSpawnData.generated.h"

class AEnemyCharacterBase;

USTRUCT(BlueprintType)
struct FEnemyWaveSpawnEntry
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Enemy Wave Spawn Data")
	TArray<FEnemyWave> Waves;

	int32 CurrentWave = 1;

	bool operator==(const FEnemyWaveSpawnEntry& Other) const
	{
		return Waves == Other.Waves;
	}
};

FORCEINLINE uint32 GetTypeHash(const FEnemyWaveSpawnEntry& Entry)
{
	return HashCombine(GetTypeHash(Entry.Waves), GetTypeHash(Entry.CurrentWave));
}

/*USTRUCT(BlueprintType)
struct FCurrentEnemyWaveSpawnData
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Enemy Wave Spawn Data")
	int32 CurrentTotalAdditionalEnemySpawns = 0;
};*/

UCLASS(BlueprintType)
class GP3_FPS_ROGUELITE_API UEnemyWaveSpawnData : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy Wave Spawn Data")
	bool Scalable = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy Wave Spawn Data")
	TArray<FEnemyWaveSpawnEntry> EnemyWaveSpawnDataEntries;
	
	/*UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy Wave Spawn Data")
	FCurrentEnemyWaveSpawnData CurrentEnemyWaveSpawnData;*/
};
