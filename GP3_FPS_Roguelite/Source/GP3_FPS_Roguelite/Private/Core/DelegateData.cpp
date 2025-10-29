#include "Core/DelegateData.h"

UDelegateData::FOnPlayerDied* UDelegateData::GetOnPlayerDiedDelegate()
{
	return &OnPlayerDied;
}

UDelegateData::FOnInitiatePrimaryFire* UDelegateData::GetOnInitiatePrimaryFireDelegate()
{
	return &OnInitiatePrimaryFire;
}

UDelegateData::FOnInitiateAlternateFire* UDelegateData::GetOnInitiateAlternateFireDelegate()
{
	return &OnInitiateAlternateFire;
}

UDelegateData::FOnGunReloadStarted* UDelegateData::GetOnGunReloadStartedDelegate()
{
	return &OnGunReloadStarted;
}

UDelegateData::FOnGunReloadEnded* UDelegateData::GetOnGunReloadEndedDelegate()
{
	return &OnGunReloadEnded;
}

UDelegateData::FOnGunMagEmpty* UDelegateData::GetOnGunMagEmptyDelegate()
{
	return &OnGunMagEmpty;
}

UDelegateData::FOnGunFireStarted* UDelegateData::GetOnGunFireStartedDelegate()
{
	return &OnGunFireStarted;
}

UDelegateData::FOnGunFireEnded* UDelegateData::GetOnGunFireEndedDelegate()
{
	return &OnGunFireEnded;
}

UDelegateData::FOnMeleeKickStarted* UDelegateData::GetOnMeleeKickStartedDelegate()
{
	return &OnMeleeKickStarted;
}

UDelegateData::FOnMeleeKickEnded* UDelegateData::GetOnMeleeKickEndedDelegate()
{
	return &OnMeleeKickEnded;
}

UDelegateData::FOnNewMagInserted* UDelegateData::GetOnNewMagInsertedDelegate()
{
	return &OnNewMagInserted;
}

UDelegateData::FOnShopOpened* UDelegateData::GetOnShopOpenedDelegate()
{
	return &OnShopOpened;
}

UDelegateData::FOnDemonicEssenceObtained* UDelegateData::GetOnDemonicEssenceObtained()
{
	return &OnDemonicEssenceObtained;
}

UDelegateData::FOnPurifiedDemonicEssenceObtained* UDelegateData::GetOnPureDemonicEssenceObtained()
{
	return &OnPurifiedDemonicEssenceObtained;
}

UDelegateData::FOnMeleeLanded* UDelegateData::GetOnMeleeLandedDelegate()
{
	return &OnMeleeLanded;
}

UDelegateData::FOnRefreshModules* UDelegateData::GetOnStartRefreshModules()
{
	return &OnStartRefreshModules;
}

UDelegateData::FOnSelectedItem* UDelegateData::GetOnSelectedItemDelegate()
{
	return &OnSelectedItem;
}

UDelegateData::FOnDeselectedItem* UDelegateData::GetOnDeselectedItemDelegate()
{
	return &OnDeselectedItem;
}

UDelegateData::FOnRefreshModules* UDelegateData::GetOnEndRefreshModules()
{
	return &OnEndRefreshModules;
}

UDelegateData::FOnGunMagCapacityUpdated* UDelegateData::GetOnGunMagCapacityUpdatedDelegate()
{
	return &OnGunMagCapacityUpdated;
}

UDelegateData::FOnPlayerStartedJumping* UDelegateData::GetOnPlayerStartedJumpingDelegate()
{
	return &OnPlayerStartedJumping;
}

UDelegateData::FOnPlayerLanded* UDelegateData::GetOnPlayerLandedDelegate()
{
	return &OnPlayerLanded;
}

UDelegateData::FOnCriticalDamageDealt* UDelegateData::GetOnCriticalDamageDealtDelegate()
{
	return &OnCriticalDamageDealt;
}

UDelegateData::FOnPlayerEquippedNewWeapon* UDelegateData::GetOnPlayerEquippedNewWeaponDelegate()
{
	return &OnPlayerEquippedNewWeapon;
}

UDelegateData::FOnPlayerEnteredDoor* UDelegateData::GetOnPlayerEnteredDoorDelegate()
{

	return &OnPlayerEnteredDoor;
}

UDelegateData::FOnPlayerCanCancelReload* UDelegateData::GetOnPlayerCanCancelReloadDelegate()
{
	return &OnPlayerCanCancelReload;
}

UDelegateData::FOnPlayerCannotCancelReload* UDelegateData::GetOnPlayerCannotCancelReloadDelegate()
{
	return &OnPlayerCannotCancelReload;
}

UDelegateData::FOnGunLevelledUp* UDelegateData::GetOnBeginGunLevelUpDelegate()
{
	return &OnBeginGunLevelUp;
}

UDelegateData::FOnGunLevelledUp* UDelegateData::GetOnGunLevelledUpDelegate()
{
	return &OnGunLevelledUp;
}

UDelegateData::FOnGunLevelCapReached* UDelegateData::GetOnGunLevelCapReachedDelegate()
{
	return &OnGunLevelCapReached;
}

UDelegateData::FOnGunBecameIdle* UDelegateData::GetOnGunBecameIdleDelegate()
{
	return &OnGunBecameIdle;
}

UDelegateData::FOnModuleConsumed* UDelegateData::GetOnModuleConsumedDelegate()
{
	return &OnModuleConsumed;
}

UDelegateData::FOnItemExclusivityBounce* UDelegateData::GetOnItemExclusivityBounceDelegate()
{
	return &OnItemExclusivityBounce;
}

UDelegateData::FOnFailEquip* UDelegateData::GetOnFailEquipDelegate()
{
	return &OnFailEquip;
}

UDelegateData::FOnPlayerSelectedEvolution* UDelegateData::GetOnPlayerSelectedEvolutionDelegate()
{
	return &OnPlayerSelectedEvolution;
}

//Stat Modifier Conditions
UDelegateData::FOnTargetKilled* UDelegateData::GetOnTargetKilledDelegate()
{
	return &OnTargetKilled;
}

UDelegateData::FOnTargetKilled* UDelegateData::GetOnTargetKilledWithMeleeDelegate()
{
	return &OnTargetKilledWithMelee;
}

FOnCondition2* UDelegateData::GetOnTargetCriticalHitWithAnyProjectileDelegate()
{
	return &OnTargetCriticalHitWithAnyProjectile;
}

FOnCondition2* UDelegateData::GetOnTargetCriticalHitWithPrimaryProjectileDelegate()
{
	return &OnTargetCriticalHitWithPrimaryProjectile;
}

FOnCondition2* UDelegateData::GetOnTargetCriticalHitWithAlternateProjectileDelegate()
{
	return &OnTargetCriticalHitWithAlternateProjectie;
}

FOnCondition* UDelegateData::GetOnProjectileHitSuccessfulDelegate()
{
	return &OnProjectileHitSuccessful;
}

UDelegateData::FOnTargetHitWithProjectile* UDelegateData::GetOnTargetHitWithProjectileDelegate()
{
	return &OnTargetHitWithProjectile;
}

FOnCondition* UDelegateData::GetOnMeleeKickHit()
{
	return &OnMeleeKickHit;
}

FOnCondition* UDelegateData::GetOnFireAnyProjectile()
{
	return &OnFireAnyProjectile;
}

FOnCondition* UDelegateData::GetOnAirTimeStart()
{
	return &OnAirTimeStart;
}

FOnCondition* UDelegateData::GetOnAirTimeEnd()
{
	return &OnAirTimeEnd;
}

FOnCondition* UDelegateData::GetOnDashStart()
{
	return &OnDashStart;
}

FOnCondition* UDelegateData::GetOnDashEnd()
{
	return &OnDashEnd;
}

FOnCondition* UDelegateData::GetOnReloadStart()
{
	return &OnReloadStart;
}

FOnCondition* UDelegateData::GetOnReloadEnd()
{
	return &OnReloadEnd;
}
