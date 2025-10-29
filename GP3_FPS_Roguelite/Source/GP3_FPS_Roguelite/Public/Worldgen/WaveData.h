#pragma once

#include "CoreMinimal.h"
#include "Enemies/EnemyCharacterBase.h"
#include "Worldgen/WaveEnemyType.h"
#include "WaveData.generated.h"

class AEnemyCharacterBase;

USTRUCT(BlueprintType)
struct FEnemyWaveEntry
{
	GENERATED_BODY()
	
	//UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Enemy Wave System")
	//EEnemyType EnemyType;
	//TSubclassOf<AEnemyCharacterBase> EnemyBlueprint;

	// Number of enemies of this type in this specific wave to spawn
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Enemy Wave System")
	//int32 NumberToSpawn = 0;
	int32 NumberToSpawn;

	//Add stat modifiers here?
	
	FEnemyWaveEntry() : NumberToSpawn(0) {}
	
	/*FEnemyWaveEntry(const EEnemyType EnemyType, const int32 NumberToSpawn) :
		EnemyType(EnemyType), NumberToSpawn(NumberToSpawn)
	{
		this->EnemyBlueprint = EnemyBlueprint;
		this->NumberToSpawn = NumberToSpawn;
	}*/

	bool operator==(const FEnemyWaveEntry& Other) const
	{
		return NumberToSpawn == Other.NumberToSpawn;
	}
};

FORCEINLINE uint32 GetTypeHash(const FEnemyWaveEntry& Entry)
{
	return GetTypeHash(Entry.NumberToSpawn);
}

USTRUCT(BlueprintType)
struct FEnemyWave
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Enemy Wave System")
	TMap<EWaveEnemyType, FEnemyWaveEntry> EnemyWaveEntries;

	// How many enemies the player must kill to trigger the next wave
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Enemy Wave System")
	int32 KillThresholdToNextWave = 0;

	FEnemyWave()
	{
		/*if (KillThresholdToNextWave < 0)
		{
			this->KillThresholdToNextWave = 0;
		}
		else
		{
			this->KillThresholdToNextWave = KillThresholdToNextWave;
		}*/
		
		//if (EnemyWaveEntries.Num() < static_cast<int32>(EEnemyType::Count))
		if (EnemyWaveEntries.Num() < StaticEnum<EWaveEnemyType>()->NumEnums()-1)
		{
			for (EWaveEnemyType EnemyType : TEnumRange<EWaveEnemyType>())
			{
				if (!EnemyWaveEntries.Contains(EnemyType))
				{
					EnemyWaveEntries.Add(EnemyType, FEnemyWaveEntry());
				}
			}
		}
	}

	// comparison operators
	bool operator==(const FEnemyWave& Other) const
	{
		return KillThresholdToNextWave == Other.KillThresholdToNextWave
			&& EnemyWaveEntries.OrderIndependentCompareEqual(Other.EnemyWaveEntries);
	}

	bool operator<(const FEnemyWave& Other) const
	{
		// Probably arbitrary, just for fixing the compiler error
		return EnemyWaveEntries.Num() < Other.EnemyWaveEntries.Num();
	}
};

FORCEINLINE uint32 GetTypeHash(const FEnemyWave& Wave)
{
	uint32 Hash = 0;
	for (const auto& Pair : Wave.EnemyWaveEntries)
	{
		Hash = HashCombine(Hash, GetTypeHash(Pair.Key));
		Hash = HashCombine(Hash, GetTypeHash(Pair.Value));
	}
	Hash = HashCombine(Hash, GetTypeHash(Wave.KillThresholdToNextWave));
	
	return Hash;
}
