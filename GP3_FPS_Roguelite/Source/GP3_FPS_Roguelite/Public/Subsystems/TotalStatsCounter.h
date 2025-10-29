#pragma once

#include "CoreMinimal.h"
#include "Core/RoguelikeGameState.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "TotalStatsCounter.generated.h"

UCLASS()
class GP3_FPS_ROGUELITE_API UTotalStatsCounter : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	void PostWorldInitialize(UWorld* World, const UWorld::InitializationValues InitValues);
	void MyBeginPlay();
	void OnWorldCleanUpHandle(UWorld* World, bool bSessionEnded, bool bCleanupResources);
	virtual void Deinitialize() override;
	
	UFUNCTION(BlueprintCallable) void StartCountingValues(); //upon entering first room
	UFUNCTION(BlueprintCallable) void StopCountingValues(); //upon dying
	UFUNCTION(BlueprintCallable) void ResetValues(); //upon continue after dying

	UFUNCTION(BlueprintCallable) void AddSectorsCleared();
	UFUNCTION(BlueprintCallable) void AddGameTime(float Value);
	UFUNCTION(BlueprintCallable) void AddKills(AActor* Killer, AActor* Killee);
	UFUNCTION(BlueprintCallable) void AddMeleeKills();
	UFUNCTION(BlueprintCallable) void AddDamageDealt(float Value);
	
	UFUNCTION() bool GetShouldCountValues();
	
protected:
	UPROPERTY() ARoguelikeGameState* m_GameState;
	
	UPROPERTY() bool ShouldCountValues = false;
	
	UPROPERTY(BlueprintReadOnly) int SectorsCleared = 0;
	UPROPERTY(BlueprintReadOnly) float GameTime = 0;
	UPROPERTY(BlueprintReadOnly) int Kills = -1;
	UPROPERTY(BlueprintReadOnly) int MeleeKills = 0;
	UPROPERTY(BlueprintReadOnly) float DamageDealt = 0;
};
