#pragma once

#include "CoreMinimal.h"
#include "Enemies/EnemyCharacterBase.h"
#include "Worldgen/WaveEnemyType.h"
#include "EnemySpawnScalingData.generated.h"

class AEnemyCharacterBase;

USTRUCT(BlueprintType)
struct FEnemySpawnScalingEntry
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Enemy Spawn Scale Entry")
	int32 SectorToChangeInAndOnwards = 2; //prevent to input 1 or less!
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Enemy Spawn Scale Entry")
	EWaveEnemyType EnemyType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Enemy Spawn Scale Entry")
	int32 EnemyIncreasePerSector = 1;

	FEnemySpawnScalingEntry() : EnemyType(EWaveEnemyType::Melee){}

	bool operator==(const FEnemySpawnScalingEntry& Other) const
	{
		return SectorToChangeInAndOnwards == Other.SectorToChangeInAndOnwards && EnemyType == Other.EnemyType &&
			EnemyIncreasePerSector == Other.EnemyIncreasePerSector;
	}
};

FORCEINLINE uint32 GetTypeHash(const FEnemySpawnScalingEntry& Entry)
{
	return HashCombine(HashCombine(GetTypeHash(Entry.SectorToChangeInAndOnwards), GetTypeHash(Entry.EnemyType)),
		GetTypeHash(Entry.EnemyIncreasePerSector)
	);
}

USTRUCT(BlueprintType)
struct FCurrentEnemySpawnScalingData
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Enemy Spawn Scaling")
	int32 CurrentEnemyIncrease = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Enemy Spawn Scaling")
	int32 SectorThisWasChanged = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Enemy Spawn Scaling")
	int32 CurrentTotalAdditionalEnemySpawns = 0;
};

UCLASS(BlueprintType)
class GP3_FPS_ROGUELITE_API UEnemySpawnScalingData : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy Spawn Scaling")
	TSet<FEnemySpawnScalingEntry> EnemySpawnScalingEntries;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Enemy Spawn Scaling")
	TMap<EWaveEnemyType, FCurrentEnemySpawnScalingData> CurrentEnemySpawnScaling;
};
