#pragma once

#include "CoreMinimal.h"
#include "MusicManager.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Worldgen/DungeonManager.h"
#include "Worldgen/Sector.h"
#include "AudioSubsystem.generated.h"


#pragma region Enums
class FAkAudioDevice;

UENUM(BlueprintType)
enum class EGameplayState : uint8
{
	PreFirstBattle	= 0,
	InBattle		= 1,
	BetweenBattles	= 2
};
#pragma endregion


UCLASS()
class GP3_FPS_ROGUELITE_API UAudioSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	//Init functions
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	void PostWorldInitializeOnce(UWorld* World, const UWorld::InitializationValues InitValues);
	virtual void Deinitialize() override;
	
	void PostWorldInitializeEverytime(UWorld* World, const UWorld::InitializationValues InitValues);
	void MyBeginPlay();
	void WorldCleanUpEverytime(UWorld* World, bool bSessionEnded, bool bCleanupResources);

	//functions to bind to delegates
	UFUNCTION() void SetLocationStateBasedOnSector();
	UFUNCTION() void OnTargetKilled(AActor* KilledTarget, AActor* Killer);
	UFUNCTION() void SetGameplayStateBasedOnEnemiesLeft();
	UFUNCTION() void SetGameplayStateBasedOnEnemiesLeft2(const TArray<AEnemyCharacterBase*>& SpawnedEnemies);
	//UFUNCTION() void OnPlayerDeath();
	//UFUNCTION() void OnPlayerRevival();

	//SetStates
	FString SetState(ESectorType State);
	FString SetState(EGameplayState State);

	//Getters
	UFUNCTION(BlueprintCallable) UMusicManager* GetMusicManager();

protected:
	FAkAudioDevice* AudioDevice = nullptr;
	
	UPROPERTY() URogueliteGameInstance* GameInstance = nullptr;
	UPROPERTY() UDungeonManager* DungeonManager = nullptr;
	
	UPROPERTY() UMusicManager* MusicManager = nullptr;

	UPROPERTY() ARoguelikeGameState* m_GameState = nullptr;
	
	bool bHasInitialized = false;
};
