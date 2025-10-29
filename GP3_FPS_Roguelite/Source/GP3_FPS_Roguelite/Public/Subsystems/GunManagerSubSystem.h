#pragma once

#include "CoreMinimal.h"
#include "DataAssets/GunData.h"
#include "Enums/GunType.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GunManagerSubSystem.generated.h"

class URogueliteGameInstance;
class UGunStatData;
class UGunData;
class ARoguelikeGameState;
class UGunComponent;


UCLASS()
class UProgressionDataForFiringModeObject : public UObject
{
	GENERATED_BODY()

public:
	UProgressionDataForFiringModeObject(const FObjectInitializer& ObjectInitializer){}

	UPROPERTY(BlueprintReadOnly)
	float Damage;
	UPROPERTY(BlueprintReadOnly)
	float PoiseDamage;
	UPROPERTY(BlueprintReadOnly)
	float FireRate;
	UPROPERTY(BlueprintReadOnly)
	int32 GridCapacity;
};
UCLASS()
class UDefaultDataForFiringModeObject : public UObject
{
	GENERATED_BODY()

public:
	UDefaultDataForFiringModeObject(const FObjectInitializer& ObjectInitializer){}
	
	TSubclassOf<APlayerProjectile> ProjectileToBeFired;
	UPROPERTY(BlueprintReadOnly)
	int32 AmmoConsumption;
	UPROPERTY(BlueprintReadOnly)
	float CriticalRate;
	UPROPERTY(BlueprintReadOnly)
	float CriticalMultiplier;
	UPROPERTY(BlueprintReadOnly)
	float StunDamageMultiplier;
	UPROPERTY(BlueprintReadOnly)
	float Range;
};

UCLASS()
class GP3_FPS_ROGUELITE_API UGunManagerSubSystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
public:
	UGunStatData* GetStatDataForWeapon();
	UDefaultDataForFiringModeObject* GetDefaultDataForPrimaryFiringMode();
	UDefaultDataForFiringModeObject* GetDefaultDataForAlternateFiringMode();
	UProgressionDataForFiringModeObject* GetProgressionDataForPrimaryFiringMode();
	UProgressionDataForFiringModeObject* GetProgressionDataForAlternateFiringMode();
	
	void UpdateGunManagerWithNewGameStateReference(ARoguelikeGameState* GameState);
	void UpdateGunManagerWithNewGunComponentReference(UGunComponent* GunComponent);

	UFUNCTION(BlueprintCallable)
	void ResetToDefaultWeapon();
	

	UFUNCTION(BlueprintCallable)
	bool PlayerWeaponReachedMaxLevel();
	void SubscribeToDelegates();
	void UnsubscribeFromDelegates();

	UFUNCTION(BlueprintCallable)
	int32 GetPlayerWeaponLevel();
	UFUNCTION(BlueprintCallable)
	int32 GetPlayerWeaponClassLevel();
	UFUNCTION(BlueprintCallable)
	void EquipGun(EGunType GunType);
	
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;


protected:
	UPROPERTY()
	TObjectPtr<URogueliteGameInstance> m_GameInstance;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Gun Data")
	TObjectPtr<UGunData> m_GunDataAsset;

	UPROPERTY()
	TObjectPtr<UDefaultDataForFiringModeObject> m_CurrentPrimaryFiringModeDefaultData;

	UPROPERTY()
	TObjectPtr<UDefaultDataForFiringModeObject> m_CurrentAlternateFiringModeDefaultData;

	UPROPERTY()
	TArray<UProgressionDataForFiringModeObject*> m_CurrentPrimaryFiringModeProgressionData;

	UPROPERTY()
	TArray<UProgressionDataForFiringModeObject*> m_CurrentAlternateFiringModeProgressionData;

	UPROPERTY()
	TSoftObjectPtr<ARoguelikeGameState> m_CurrentLevelGameState;

	UPROPERTY()
	TSoftObjectPtr<UGunComponent> m_PlayerGunComponent;

	UPROPERTY()
	TObjectPtr<UGunStatData> m_CurrentWeaponStatData = nullptr;

	UPROPERTY()
	TMap<TEnumAsByte<EGunType>, UGunStatData*> m_GunInformation;

	UFUNCTION()
	void UpdateGunLevelData();

	UFUNCTION()
	void OnPlayerSelectedEvolution(EGunType GunType);

	UFUNCTION()
	void OnPlayerDied();
	
	int32 m_CurrentPlayerWeaponLevel = 1;
	int32 m_CurrentPlayerWeaponClassLevel = 0;

	EGunType m_CurrentGunType;


private:
	
	void RefreshWeaponStatData();
	void InitializeGunInformation();
	void ReloadGunData();
	void LoadDefaultDataForFiringMode(UDefaultDataForFiringModeObject* DefaultFiringModeObject, const FFiringModeDefaultData& DefaultFiringModeStruct);
	void LoadProgressionData(TArray<UProgressionDataForFiringModeObject*>& ProgressionDataObject, TArray<FFiringModeProgressionData> ProgressionDataStructArray);
};
