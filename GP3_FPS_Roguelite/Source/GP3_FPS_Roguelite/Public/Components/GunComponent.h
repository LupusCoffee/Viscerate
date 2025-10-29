#pragma once

#include "CoreMinimal.h"
#include "StatModifiableComponentBase.h"
#include "VFXManagerComponent.h"
#include "Components/ActorComponent.h"
#include "Enums/FiringMode.h"
#include "Enums/GunType.h"
#include "StateMachines/PlayerStateMachine.h"
#include "Math/Transform.h"
#include "Projectiles/PlayerProjectile.h"
#include "Subsystems/GunManagerSubSystem.h"
#include "GunComponent.generated.h"

class UGunStatData;
class URogueliteGameInstance;
class ARoguelikeGameState;
class AMainCharacterController;
class UGunStateMachine;
class UGunData;
class UGunManagerSubSystem;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent), Blueprintable)
class GP3_FPS_ROGUELITE_API UGunComponent : public UStatModifiableComponentBase
{
	GENERATED_BODY()

public:
	UGunComponent();
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
		FActorComponentTickFunction* ThisTickFunction) override;
	
	ARoguelikeGameState* GetGameState();

	UFUNCTION(BlueprintCallable)
	void EquipNewDefaultGun();
	UFUNCTION(BlueprintCallable)
	void FireGunPrimary();
	UFUNCTION(BlueprintCallable)
	void FireGunAlternate();
	UFUNCTION(BlueprintCallable)
	void InitializeGunComponent(USkeletalMeshComponent* GunSkeletalMesh,
		AMainCharacterController* PlayerController,
		UVFXManagerComponent* VFXManager);
	UFUNCTION(BlueprintCallable)
	void OnFireInput(FHitResult HitScanResult, EFiringMode FiringMode);
	UFUNCTION(BlueprintCallable)
	void ReloadGun();
	UFUNCTION(BlueprintCallable)
	void OnPlayerKicked();
	UFUNCTION(BlueprintCallable)
	void UpgradeGun();
	UFUNCTION(BlueprintCallable)
	EFiringMode GetCurrentFiringMode();
	UFUNCTION(BlueprintCallable)
	EGunType GetCurrentGunType();
	UFUNCTION(BlueprintCallable)
	float GetBaseStunDamageMultiplier();
	UFUNCTION(BlueprintCallable)
	float GetReloadTime();
	UFUNCTION(BlueprintCallable)
	USkeletalMeshComponent* GetGunSkeletalMeshComponent() const;
	UFUNCTION(BlueprintCallable)
	UDefaultDataForFiringModeObject* GetDefaultDataForPrimaryFiringMode() const;
	UFUNCTION(BlueprintCallable)
	UDefaultDataForFiringModeObject* GetDefaultDataForAlternateFiringMode() const;
	UFUNCTION(BlueprintCallable)
	UProgressionDataForFiringModeObject* GetProgressionDataForFiringMode() const;
	UFUNCTION(BlueprintCallable)
	UProgressionDataForFiringModeObject* GetProgressionDataForAlternateFiringMode() const;
	UFUNCTION(BlueprintCallable)
	UVFXManagerComponent* GetVFXManager();
	UFUNCTION()
	void OnPlayerSelectedEvolution();
	
	bool GunMagIsEmpty();
	void RemoveBulletsFromMagazine(int32 Amount);
	void RefreshAmmoCapacity();
	void NotifyEveryoneOfMagCapacityChange();
	

	UFUNCTION() virtual float Modify(EStats StatToModify, ECalculationType ModificationType, float Value) override;
	UFUNCTION() virtual float GetValue(EStats StatToGet) override;

	FHitResult m_CurrentHitScanResult;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(BlueprintReadOnly)
	TEnumAsByte<EGunType> m_CurrentGunType;

	UPROPERTY(BlueprintReadOnly)
	UVFXManagerComponent* m_VFXManager = nullptr;

	UPROPERTY(BlueprintReadOnly)
	float m_ReloadTime = 0.0f;

	UPROPERTY(BlueprintReadOnly)
	int32 m_MaxAmmo = 0;

	UPROPERTY(BlueprintReadOnly)
	float m_BaseStunDamageMultiplier = 0.0f;
	
	UPROPERTY(BlueprintReadOnly)
	int32 m_PrimaryFireAmmoConsumption = 0;

	UPROPERTY(BlueprintReadOnly)
	int32 m_AlternateFireAmmoConsumption = 0;
	
	UPROPERTY(BlueprintReadOnly)
	UDefaultDataForFiringModeObject* m_CurrentPrimaryFiringModeDefaultData = nullptr;

	UPROPERTY(BlueprintReadOnly)
	UDefaultDataForFiringModeObject* m_CurrentAlternateFiringModeDefaultData = nullptr;

	UPROPERTY(BlueprintReadOnly)
	UProgressionDataForFiringModeObject* m_CurrentPrimaryFiringModeProgressionData = nullptr;

	UPROPERTY(BlueprintReadOnly)
	UProgressionDataForFiringModeObject* m_CurrentAlternateFiringModeProgressionData = nullptr;
	
	UPROPERTY(BlueprintReadOnly)
	USkeletalMeshComponent* m_GunSkeletalMesh = nullptr;
	
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UFUNCTION()
	void OnPlayerDied();

	UFUNCTION()
	void OnPlayerKickEnded();

	UFUNCTION()
	void OnGunReloadEnded();

	UFUNCTION()
	void OnPlayerCannotCancelReload();
	
private:
	UPROPERTY()
	TObjectPtr<UGunStateMachine> m_PrimaryFireStateMachine;
	UPROPERTY()
	TObjectPtr<UGunStateMachine> m_AlternateFireStateMachine;
	UPROPERTY()
	TObjectPtr<UPlayerStateMachine> m_PlayerStateMachine;
	UPROPERTY()
	TObjectPtr<AMainCharacterController> m_PlayerController;
	UPROPERTY()
	TObjectPtr<ARoguelikeGameState> m_GameState;
	UPROPERTY()
	TObjectPtr<URogueliteGameInstance> m_GameInstance;
	UPROPERTY()
	TObjectPtr<UGunManagerSubSystem> m_GunManagerSubsystem;
	UPROPERTY()
	TObjectPtr<APlayerCharacter> m_PlayerCharacter;

	bool b_GunMagEmpty = false;
	bool b_PlayerDead = false;
	bool b_PlayerKicking = false;
	bool b_CanCancelReload = true;
	int32 m_CurrentAmmoCapacity;
	EFiringMode m_CurrentFiringMode;
	
	void UpdateGunStats(); 
	void UpdateStateMachines();
	void SubscribeToDelegates();
	void UnsubscribeFromDelegates();
};



