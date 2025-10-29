#pragma once

#include "CoreMinimal.h"
#include "Enums/FiringMode.h"
#include "Enums/GunType.h"
#include "UObject/Object.h"
#include "DelegateData.generated.h"

//Used in Module list
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCondition, UStatHandlerComponent*, StatHandlerToAffect);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnCondition2, UStatHandlerComponent*, StatHandlerOfAttacker, UStatHandlerComponent*, StatHandlerOfVictim);

UCLASS(BlueprintType)
class GP3_FPS_ROGUELITE_API UDelegateData : public UObject
{
	GENERATED_BODY()

private:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPlayerDied);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnPlayerDied OnPlayerDied;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnGunFireStarted, EFiringMode, FiringMode, float, FiringAnimationSpeed,
		EGunType, GunType);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnGunFireStarted OnGunFireStarted;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGunFireEnded, EFiringMode, FiringMode);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnGunFireEnded OnGunFireEnded;
	
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnGunMagCapacityUpdated, int32, CurrentAmmoCapacity, int32, MaxAmmoCapacity);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnGunMagCapacityUpdated OnGunMagCapacityUpdated;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGunMagEmpty);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnGunMagEmpty OnGunMagEmpty;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnGunReloadStarted, float, GunReloadTime, EGunType, GunType);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnGunReloadStarted OnGunReloadStarted;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGunReloadEnded);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnGunReloadEnded OnGunReloadEnded;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGunBecameIdle);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnGunBecameIdle OnGunBecameIdle;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnShopOpened);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnShopOpened OnShopOpened;
	
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPlayerStartedJumping);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnPlayerStartedJumping OnPlayerStartedJumping;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPlayerLanded);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnPlayerLanded OnPlayerLanded;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGunLevelledUp, int32, NextLevelForGun);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnGunLevelledUp OnBeginGunLevelUp;
	
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnGunLevelledUp OnGunLevelledUp;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerSelectedEvolution, EGunType, NewGunType);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnPlayerSelectedEvolution OnPlayerSelectedEvolution;
	
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGunLevelCapReached, EGunType, GunType);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnGunLevelCapReached OnGunLevelCapReached;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnModuleConsumed);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnModuleConsumed OnModuleConsumed;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnItemExclusivityBounce);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnItemExclusivityBounce OnItemExclusivityBounce;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnFailEquip);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnFailEquip OnFailEquip;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnMeleeLanded);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnMeleeLanded OnMeleeLanded;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMeleeKickStarted, float, MeleeAnimationSpeed);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnMeleeKickStarted OnMeleeKickStarted;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnMeleeKickEnded);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnMeleeKickEnded OnMeleeKickEnded;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSelectedItem);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnSelectedItem OnSelectedItem;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDeselectedItem);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnDeselectedItem OnDeselectedItem;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnRefreshModules);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnRefreshModules OnStartRefreshModules;
	FOnRefreshModules OnEndRefreshModules;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDemonicEssenceObtained);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnDemonicEssenceObtained OnDemonicEssenceObtained;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPurifiedDemonicEssenceObtained);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnPurifiedDemonicEssenceObtained OnPurifiedDemonicEssenceObtained;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnInitiatePrimaryFire);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnInitiatePrimaryFire OnInitiatePrimaryFire;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnInitiateAlternateFire);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnInitiateAlternateFire OnInitiateAlternateFire;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnNewMagInserted);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnNewMagInserted OnNewMagInserted;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPlayerEnteredDoor);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnPlayerEnteredDoor OnPlayerEnteredDoor;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPlayerCanCancelReload);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnPlayerCanCancelReload OnPlayerCanCancelReload;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPlayerCannotCancelReload);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnPlayerCannotCancelReload OnPlayerCannotCancelReload;
	
	//Target Hits / crits / kills
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnTargetKilled, AActor*, KilledTarget, AActor*, Killer);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Target Events")
	FOnTargetKilled OnTargetKilled;
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Target Events")
	FOnTargetKilled OnTargetKilledWithMelee;
	
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCriticalDamageDealt);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnCriticalDamageDealt OnCriticalDamageDealt;
	
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnTargetHitWithProjectile, UStatHandlerComponent*, StatHandlerToAffect, EFiringMode, FiringMode);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnTargetHitWithProjectile OnTargetHitWithProjectile;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerEquippedNewWeapon, EGunType, GunType);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnPlayerEquippedNewWeapon OnPlayerEquippedNewWeapon;
	
	//FOnConditions
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnCondition OnProjectileHitSuccessful;
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnCondition OnMeleeKickHit;

	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnCondition2 OnTargetCriticalHitWithAnyProjectile;
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnCondition2 OnTargetCriticalHitWithPrimaryProjectile;
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnCondition2 OnTargetCriticalHitWithAlternateProjectie;
	

	
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnCondition OnFireAnyProjectile;
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnCondition OnAirTimeStart;
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnCondition OnAirTimeEnd;
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnCondition OnDashStart;
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnCondition OnDashEnd; //should i??
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnCondition OnReloadStart;
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Player Events")
	FOnCondition OnReloadEnd;

	

public:
	UDelegateData(const FObjectInitializer& ObjectInitializer){}
	FOnPlayerDied* GetOnPlayerDiedDelegate();
	FOnInitiatePrimaryFire* GetOnInitiatePrimaryFireDelegate();
	FOnInitiateAlternateFire* GetOnInitiateAlternateFireDelegate();
	FOnGunReloadStarted* GetOnGunReloadStartedDelegate();
	FOnGunReloadEnded* GetOnGunReloadEndedDelegate();
	FOnGunMagEmpty* GetOnGunMagEmptyDelegate();
	FOnGunFireStarted* GetOnGunFireStartedDelegate();
	FOnGunFireEnded* GetOnGunFireEndedDelegate();
	FOnGunMagCapacityUpdated* GetOnGunMagCapacityUpdatedDelegate();
	FOnPlayerStartedJumping* GetOnPlayerStartedJumpingDelegate();
	FOnPlayerLanded* GetOnPlayerLandedDelegate();
	FOnGunLevelledUp* GetOnBeginGunLevelUpDelegate();
	FOnGunLevelledUp* GetOnGunLevelledUpDelegate();
	FOnGunLevelCapReached* GetOnGunLevelCapReachedDelegate();
	FOnGunBecameIdle* GetOnGunBecameIdleDelegate();
	FOnMeleeKickStarted* GetOnMeleeKickStartedDelegate();
	FOnMeleeKickEnded* GetOnMeleeKickEndedDelegate();
	FOnNewMagInserted* GetOnNewMagInsertedDelegate();
	FOnShopOpened* GetOnShopOpenedDelegate();
	FOnDemonicEssenceObtained* GetOnDemonicEssenceObtained();
	FOnPurifiedDemonicEssenceObtained* GetOnPureDemonicEssenceObtained();
	FOnMeleeLanded* GetOnMeleeLandedDelegate();
	FOnRefreshModules* GetOnStartRefreshModules();
	FOnRefreshModules* GetOnEndRefreshModules();
	FOnModuleConsumed* GetOnModuleConsumedDelegate();
	FOnItemExclusivityBounce* GetOnItemExclusivityBounceDelegate();
	FOnFailEquip* GetOnFailEquipDelegate();
	FOnPlayerSelectedEvolution* GetOnPlayerSelectedEvolutionDelegate();
	FOnSelectedItem* GetOnSelectedItemDelegate();
	FOnDeselectedItem* GetOnDeselectedItemDelegate();
	FOnCriticalDamageDealt* GetOnCriticalDamageDealtDelegate();
	FOnPlayerEquippedNewWeapon* GetOnPlayerEquippedNewWeaponDelegate();
	FOnPlayerEnteredDoor* GetOnPlayerEnteredDoorDelegate();
	FOnPlayerCanCancelReload* GetOnPlayerCanCancelReloadDelegate();
	FOnPlayerCannotCancelReload* GetOnPlayerCannotCancelReloadDelegate();
	
	//Stat Modifier Conditions
	FOnTargetKilled* GetOnTargetKilledDelegate();
	FOnTargetKilled* GetOnTargetKilledWithMeleeDelegate();
	
	FOnCondition2* GetOnTargetCriticalHitWithAnyProjectileDelegate();
	FOnCondition2* GetOnTargetCriticalHitWithPrimaryProjectileDelegate();
	FOnCondition2* GetOnTargetCriticalHitWithAlternateProjectileDelegate();
	
	FOnCondition* GetOnProjectileHitSuccessfulDelegate();
	FOnTargetHitWithProjectile* GetOnTargetHitWithProjectileDelegate();
	FOnCondition* GetOnMeleeKickHit();
	FOnCondition* GetOnFireAnyProjectile();

	FOnCondition* GetOnAirTimeStart();
	FOnCondition* GetOnAirTimeEnd();
	FOnCondition* GetOnDashStart();
	FOnCondition* GetOnDashEnd();
	FOnCondition* GetOnReloadStart();
	FOnCondition* GetOnReloadEnd();
};



