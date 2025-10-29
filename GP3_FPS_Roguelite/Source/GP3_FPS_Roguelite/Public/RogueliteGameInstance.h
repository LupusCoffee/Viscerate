// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AudioSystem/MusicManagerConfig.h"
#include "Engine/GameInstance.h"
#include "Worldgen/EnemySpawnScalingData.h"
#include "Worldgen/EnemyWaveSpawnData.h"
#include "NiagaraSystem.h"
#include "RogueliteGameInstance.generated.h"

enum class EUpgradeType : uint8;
class UUpgradeManager;
class URogueliteProgressionSave;
class UGunStatData;
class AItemBase;
class UModule;
class UModuleDatabase;
class USector;
class UGunData;
class ARoguelikeGameState;
class AEnemyCharacterBase;


UCLASS()
class GP3_FPS_ROGUELITE_API URogueliteGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	virtual void Init() override;
	virtual void OnStart() override;
	virtual void OnMapLoaded(UWorld* LoadedWorld);
	
	UGunData* GetGunData() const;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dungeon")
	USector* SectorConfig = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Enemy Spawn Data")
	UEnemyWaveSpawnData* EnemyWaveSpawnData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Enemy Spawn Scaling")
	UEnemySpawnScalingData* EnemySpawnScalingData = nullptr;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Dungeon")
	UModuleDatabase* ModuleDatabase = nullptr;

	UPROPERTY()
	TArray<TSubclassOf<UModule>> AvailableModules;
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<AItemBase> PhysicalItem;

	UPROPERTY(EditAnywhere, Category = "Audio")
	UMusicManagerConfig* MusicManagerConfig;

	TSubclassOf<UModule> GetRandomModule();
	TSubclassOf<UModule> GetShopModule();

	UFUNCTION(BlueprintCallable, Category="Dungeon")
	void ResetModuleAvailability();

	void UpdateGameInstanceWithNewGameStateReference(ARoguelikeGameState* GameState);
	void SubscribeToDelegates();
	void UnsubscribeFromDelegates();

	UFUNCTION(Category = "Currency")
	void ResetInGameCurrency();
	
	UFUNCTION(BlueprintCallable, Category = "Currency")
	void AddCoinsToBank(int32 Amount);

	// Retrieves the player�s current banked coins
	UFUNCTION(BlueprintCallable, Category = "Currency")
	int32 GetBankedCoins() const;

	// Deducts �Cost� from banked coins (caller should check affordability first)
	UFUNCTION(BlueprintCallable, Category = "Currency")
	void SpendBankedCoins(int32 Amount);
	
	UFUNCTION(BlueprintCallable, Category = "Upgrade")
	UUpgradeManager* GetUpgradeManager() const { return UpgradeManager; }
	
	UFUNCTION(BlueprintCallable, Category = "Upgrade")
	void SaveProgressionToSlot();

	UFUNCTION(BlueprintCallable, Category = "Upgrade")
	void ResetProgressionData();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "SaveData")
	int BankedCoins; // These are permanent coins

	UFUNCTION(BlueprintCallable, Category = "Currency")
	int32 GetInGameCurrency() const;

	UFUNCTION(BlueprintCallable, Category = "Currency")
	void AddInGameCurrency(int32 Amount);

	UFUNCTION(BlueprintCallable, Category = "Currency")
	void SubtractInGameCurrency(int32 Amount);
	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Gun Data")
	UGunData* m_GunDataAsset;

	virtual void Shutdown() override;

	UPROPERTY()
	TObjectPtr<ARoguelikeGameState> m_CurrentLevelGameState;



	// In-memory save object for CurrentLevels
	UPROPERTY()
	URogueliteProgressionSave* ProgressionSave = nullptr;
	
	UPROPERTY()
	UUpgradeManager* UpgradeManager = nullptr;

	// The DataTable asset reference. set in editor
	UPROPERTY(EditDefaultsOnly, Category = "Dungeon")
	UDataTable* UpgradeDefinitionsTable;

	// We will probably only have 1 save slot tbh
	UPROPERTY(EditDefaultsOnly, Category = "Upgrade")
	FString ProgressionSlotName = TEXT("PlayerProgressionSlot");
	
	URogueliteProgressionSave* LoadOrCreateProgressionSave();

	int32 InGameCurrency = 0;



//Events - should not be here but... not sure where to put it - was not able to get game state
protected:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FMapLoading, UWorld*, LoadedWorld);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FMapLoading OnMapStart;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSectorEntered);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnSectorEntered OnSectorEntered;

public:
	FMapLoading* GetOnMapStartDelegate() {return &OnMapStart;}
	FOnSectorEntered* GetOnSectorEnteredDelegate() {return &OnSectorEntered;}


	
	// Blueprint stuff
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Blueprints")
	UNiagaraSystem* m_SpawnPortalEffect;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Blueprints")
	TSubclassOf<AEnemyCharacterBase> m_RangedEnemy;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Blueprints")
	TSubclassOf<AEnemyCharacterBase> m_MeleeEnemy;
};
