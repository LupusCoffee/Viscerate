#include "Components/GunComponent.h"
#include "Core/RoguelikeGameState.h"
#include "RogueliteGameInstance.h"
#include "PlayerCharacter.h"
#include "RogueliteGameInstance.h"
#include "Subsystems/GunManagerSubSystem.h"
#include "Core/DelegateData.h"
#include "DataAssets/GunData.h"
#include "StateMachines/GunStateMachine.h"
#include "States/GunFiringState.h"
#include "States/GunIdleState.h"
#include "States/GunReloadingState.h"


UGunComponent::UGunComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UGunComponent::BeginPlay()
{
	Super::BeginPlay();

	m_CurrentFiringMode = Primary;
	m_CurrentAmmoCapacity = m_MaxAmmo;

	m_PrimaryFireStateMachine = NewObject<UGunStateMachine>(this); //Primary Fire State Machine Initialization
	m_AlternateFireStateMachine = NewObject<UGunStateMachine>(this); //Alternate Fire State Machine Initialization
	m_GameInstance = Cast<URogueliteGameInstance>(GetWorld()->GetGameInstance()); 
	m_GunManagerSubsystem = m_GameInstance->GetSubsystem<UGunManagerSubSystem>(); //Getting Gun Manager Subsystem reference for gun and progression data
	m_PlayerCharacter = Cast<APlayerCharacter>(GetOwner());
	m_GunManagerSubsystem->UpdateGunManagerWithNewGunComponentReference(this); //Updating Level Persistent Subsystem with GunComponentReference
	SubscribeToDelegates(); //Subscribe to Events
}

void UGunComponent::InitializeGunComponent(USkeletalMeshComponent* GunSkeletalMesh,
                                           AMainCharacterController* PlayerController,
                                           UVFXManagerComponent* UVFXManager)
{
	m_GunSkeletalMesh = GunSkeletalMesh;
	m_VFXManager = UVFXManager;
	EquipNewDefaultGun(); //Loads data from persistent manager
	m_PlayerController = PlayerController;
	m_PlayerStateMachine = Cast<APlayerCharacter>(GetOwner())->GetPlayerStateMachine();

	m_PrimaryFireStateMachine->InitGunStateMachine(Primary, PrimaryFireBulletTrailVFX, PrimaryFireBulletImpactVFX,
		this, m_CurrentPrimaryFiringModeDefaultData,
		m_CurrentPrimaryFiringModeProgressionData);
	m_AlternateFireStateMachine->InitGunStateMachine(Alternate, AlternateFireBulletTrailVFX, AlternateFireBulletImpactVFX,
		this, m_CurrentAlternateFiringModeDefaultData,
		m_CurrentAlternateFiringModeProgressionData);
}

void UGunComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	UnsubscribeFromDelegates();
}

void UGunComponent::SubscribeToDelegates()
{
	m_GameState = Cast<ARoguelikeGameState>(GetWorld()->GetGameState());
	if (m_GameState == nullptr) return;
	m_GameState->GetDelegateData()->GetOnPlayerDiedDelegate()->AddDynamic(this, &UGunComponent::OnPlayerDied);
	m_GameState->GetDelegateData()->GetOnMeleeKickEndedDelegate()->AddDynamic(this, &UGunComponent::OnPlayerKickEnded);
	m_GameState->GetDelegateData()->GetOnGunReloadEndedDelegate()->AddDynamic(this, &UGunComponent::OnGunReloadEnded);
	m_GameState->GetDelegateData()->GetOnPlayerCannotCancelReloadDelegate()->AddDynamic(this, &UGunComponent::OnPlayerCannotCancelReload);
}

void UGunComponent::UnsubscribeFromDelegates()
{
	if (m_GameState == nullptr) return;
	m_GameState->GetDelegateData()->GetOnPlayerDiedDelegate()->RemoveDynamic(this, &UGunComponent::OnPlayerDied);
	m_GameState->GetDelegateData()->GetOnMeleeKickEndedDelegate()->RemoveDynamic(this, &UGunComponent::OnPlayerKickEnded);
	m_GameState->GetDelegateData()->GetOnGunReloadEndedDelegate()->RemoveDynamic(this, &UGunComponent::OnGunReloadEnded);
	m_GameState->GetDelegateData()->GetOnPlayerCannotCancelReloadDelegate()->RemoveDynamic(this, &UGunComponent::OnPlayerCannotCancelReload);
	m_GameState = nullptr;
}

void UGunComponent::OnPlayerDied()
{
	b_PlayerDead = true;
}

void UGunComponent::OnPlayerSelectedEvolution()
{
	m_GameState->GetDelegateData()->GetOnStartRefreshModules()->Broadcast();
	
	EquipNewDefaultGun();
	UpdateStateMachines();

	m_GameState->GetDelegateData()->GetOnEndRefreshModules()->Broadcast();
}

void UGunComponent::UpdateStateMachines()
{
	m_PrimaryFireStateMachine->UpdateWithNewDefaultValues(m_CurrentPrimaryFiringModeDefaultData,
		m_CurrentPrimaryFiringModeProgressionData);
	m_AlternateFireStateMachine->UpdateWithNewDefaultValues(m_CurrentAlternateFiringModeDefaultData,
		m_CurrentAlternateFiringModeProgressionData);
}


void UGunComponent::OnPlayerKickEnded()
{
	b_PlayerKicking = false;
}

void UGunComponent::OnGunReloadEnded()
{
	b_CanCancelReload = true;
}

void UGunComponent::OnPlayerCannotCancelReload()
{
	b_CanCancelReload = false;
}

void UGunComponent::EquipNewDefaultGun()
{
	//Pulls data from Persistent Gun Manager and initializes the Gun State Machines with those pulled values
	UGunStatData* CurrentGunStatData = m_GunManagerSubsystem->GetStatDataForWeapon(); 

	if (!CurrentGunStatData)
		return;

	m_CurrentGunType = CurrentGunStatData->m_GunType.GetValue();
	m_GunSkeletalMesh->SetSkeletalMesh(CurrentGunStatData->m_GunSkeletalMesh);
	m_ReloadTime = CurrentGunStatData->m_ReloadTime;
	m_MaxAmmo = CurrentGunStatData->m_MaxAmmo;
	m_CurrentAmmoCapacity = m_MaxAmmo;
	m_BaseStunDamageMultiplier = CurrentGunStatData->m_BaseStunDamageMultiplier;

	m_CurrentPrimaryFiringModeDefaultData = m_GunManagerSubsystem->GetDefaultDataForPrimaryFiringMode();
	m_CurrentAlternateFiringModeDefaultData = m_GunManagerSubsystem->GetDefaultDataForAlternateFiringMode();
	
	UpdateGunStats(); //Refreshes data for weapon that gets changed per level
	NotifyEveryoneOfMagCapacityChange(); //Broadcasts an event holds that latest gun capacity data, i.e. Current Ammo / Max Ammo

	m_GameState->GetDelegateData()->GetOnPlayerEquippedNewWeaponDelegate()->Broadcast(CurrentGunStatData->m_GunType);
}

void UGunComponent::UpdateGunStats()
{
	m_CurrentPrimaryFiringModeProgressionData = m_GunManagerSubsystem->GetProgressionDataForPrimaryFiringMode();
	m_CurrentAlternateFiringModeProgressionData = m_GunManagerSubsystem->GetProgressionDataForAlternateFiringMode();

	m_PlayerCharacter->GetInventoryComponent()->UpdateDimensions(m_CurrentPrimaryFiringModeProgressionData->GridCapacity);
}

void UGunComponent::UpgradeGun()
{
	//note: modules get temporarily removed (yuckie)
	m_GameState->GetDelegateData()->GetOnBeginGunLevelUpDelegate()->Broadcast(m_GunManagerSubsystem->GetPlayerWeaponLevel());
	m_GameState->GetDelegateData()->GetOnStartRefreshModules()->Broadcast();

	UpdateGunStats();
	UpdateStateMachines();

	//note: modules get readded
	m_GameState->GetDelegateData()->GetOnGunLevelledUpDelegate()->Broadcast(m_GunManagerSubsystem->GetPlayerWeaponLevel());
	m_GameState->GetDelegateData()->GetOnEndRefreshModules()->Broadcast();
}

EFiringMode UGunComponent::GetCurrentFiringMode()
{
	return m_CurrentFiringMode;
}

EGunType UGunComponent::GetCurrentGunType()
{
	return m_CurrentGunType;
}

float UGunComponent::GetBaseStunDamageMultiplier()
{
	return m_BaseStunDamageMultiplier;
}

float UGunComponent::GetReloadTime()
{
	return m_ReloadTime;
}

void UGunComponent::OnFireInput(FHitResult HitScanResult, EFiringMode FiringMode)
{
	m_CurrentHitScanResult = HitScanResult;
	m_CurrentFiringMode = FiringMode;
	
	if (FiringMode == EFiringMode::Primary)
		FireGunPrimary();
	else
		FireGunAlternate();
}

void UGunComponent::FireGunPrimary()
{
	if (GunMagIsEmpty() || m_CurrentAmmoCapacity - m_PrimaryFireAmmoConsumption < 0) //Reload if gun has no ammo or if there is not enough ammo to shoot
		ReloadGun();
	
	else if (!m_PrimaryFireStateMachine->IsShooting() && !m_AlternateFireStateMachine->IsShooting()
		&& m_CurrentAmmoCapacity - m_PrimaryFireAmmoConsumption >= 0 && !b_PlayerDead && !b_PlayerKicking)
	{
		if (m_PrimaryFireStateMachine->IsReloading() || m_AlternateFireStateMachine->IsReloading())
		{
			if (b_CanCancelReload)
				m_PrimaryFireStateMachine->SwitchState(UGunIdleState::StaticClass()); //Cancel Reload and fire gun
			else return;
		}
		
		m_PrimaryFireStateMachine->SwitchState(UGunFiringState::StaticClass());
	}
}

void UGunComponent::FireGunAlternate()
{
	if (GunMagIsEmpty() || m_CurrentAmmoCapacity - m_AlternateFireAmmoConsumption < 0)
		ReloadGun();
	
	else if (!m_PrimaryFireStateMachine->IsShooting() && !m_AlternateFireStateMachine->IsShooting()
		&& m_CurrentAmmoCapacity - m_AlternateFireAmmoConsumption >= 0 && !b_PlayerDead && !b_PlayerKicking)
	{
		if (m_PrimaryFireStateMachine->IsReloading() || m_AlternateFireStateMachine->IsReloading())
		{
			if (b_CanCancelReload)
				m_PrimaryFireStateMachine->SwitchState(UGunIdleState::StaticClass());
			else return;
		}
		
		m_AlternateFireStateMachine->SwitchState(UGunFiringState::StaticClass());
	}
}

void UGunComponent::ReloadGun()
{
	if (m_PrimaryFireStateMachine->IsIdle() && m_AlternateFireStateMachine->IsIdle() && m_CurrentAmmoCapacity <
		m_MaxAmmo)
	{
		m_PrimaryFireStateMachine->SwitchState(UGunReloadingState::StaticClass());
	}
}

void UGunComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

ARoguelikeGameState* UGunComponent::GetGameState()
{
	if (m_GameState == nullptr)
	{
		m_GameState = Cast<ARoguelikeGameState>(GetGameState());
		return m_GameState;
	}
	return m_GameState;
}

void UGunComponent::OnPlayerKicked()
{
	if (m_PrimaryFireStateMachine->IsReloading() || m_AlternateFireStateMachine->IsReloading())
	{
		m_PrimaryFireStateMachine->SwitchState(UGunIdleState::StaticClass());
		m_AlternateFireStateMachine->SwitchState(UGunIdleState::StaticClass());
	}
	b_PlayerKicking = true;
}

bool UGunComponent::GunMagIsEmpty()
{
	return b_GunMagEmpty;
}

void UGunComponent::RemoveBulletsFromMagazine(int32 Amount)
{
	m_CurrentAmmoCapacity -= Amount;
	if (m_CurrentAmmoCapacity <= 0)
	{
		m_CurrentAmmoCapacity = 0;
		b_GunMagEmpty = true;
		m_GameState->GetDelegateData()->GetOnGunMagEmptyDelegate()->Broadcast();
	}
	else
		b_GunMagEmpty = false;
	
	NotifyEveryoneOfMagCapacityChange();
}

void UGunComponent::RefreshAmmoCapacity()
{
	m_CurrentAmmoCapacity = m_MaxAmmo;
	b_GunMagEmpty = false;
}

void UGunComponent::NotifyEveryoneOfMagCapacityChange()
{
	m_GameState->GetDelegateData()->GetOnGunMagCapacityUpdatedDelegate()->Broadcast(m_CurrentAmmoCapacity, m_MaxAmmo);
}

USkeletalMeshComponent* UGunComponent::GetGunSkeletalMeshComponent() const
{
	return m_GunSkeletalMesh;
}

UDefaultDataForFiringModeObject* UGunComponent::GetDefaultDataForPrimaryFiringMode() const
{
	return m_CurrentPrimaryFiringModeDefaultData;
}

UDefaultDataForFiringModeObject* UGunComponent::GetDefaultDataForAlternateFiringMode() const
{
	return m_CurrentAlternateFiringModeDefaultData;
}

UProgressionDataForFiringModeObject* UGunComponent::GetProgressionDataForFiringMode() const
{
	return m_CurrentPrimaryFiringModeProgressionData;
}

UProgressionDataForFiringModeObject* UGunComponent::GetProgressionDataForAlternateFiringMode() const
{
	return m_CurrentAlternateFiringModeProgressionData;
}

UVFXManagerComponent* UGunComponent::GetVFXManager()
{
	return m_VFXManager;
}

float UGunComponent::Modify(EStats StatToModify, ECalculationType ModificationType, float Value)
{
	switch (StatToModify)
	{
	case EStats::PlayerGun_FireRateLeft:
		return m_CurrentPrimaryFiringModeProgressionData->FireRate = Calculate(m_CurrentPrimaryFiringModeProgressionData->FireRate, Value, ModificationType);
	case EStats::PlayerGun_FireRateRight:
		return m_CurrentAlternateFiringModeProgressionData->FireRate = Calculate(m_CurrentAlternateFiringModeProgressionData->FireRate, Value, ModificationType); 
	case EStats::PlayerGun_ReloadTime:
		return m_ReloadTime = Calculate(m_ReloadTime, Value, ModificationType);
	case EStats::PlayerGun_MaxAmmo:
		m_MaxAmmo = Calculate(m_MaxAmmo, Value, ModificationType);
		if (m_CurrentAmmoCapacity > m_MaxAmmo)
		{
			m_CurrentAmmoCapacity = m_MaxAmmo;
			NotifyEveryoneOfMagCapacityChange();
		}
		return m_MaxAmmo;
	case EStats::PlayerGun_CurrentAmmo:
		m_CurrentAmmoCapacity = Calculate(m_CurrentAmmoCapacity, Value, ModificationType);
		if (m_CurrentAmmoCapacity > m_MaxAmmo) m_CurrentAmmoCapacity = m_MaxAmmo;
		NotifyEveryoneOfMagCapacityChange();
		return m_CurrentAmmoCapacity;
	case EStats::PlayerGun_AmmoConsumptionLeft:
		return m_PrimaryFireAmmoConsumption = Calculate(m_PrimaryFireAmmoConsumption, Value, ModificationType);
	case EStats::PlayerGun_AmmoConsumptionRight:
		return m_AlternateFireAmmoConsumption = Calculate(m_AlternateFireAmmoConsumption, Value, ModificationType);
	case EStats::PlayerGun_DamageLeft:
		return m_CurrentPrimaryFiringModeProgressionData->Damage = Calculate(m_CurrentPrimaryFiringModeProgressionData->Damage, Value, ModificationType);
	case EStats::PlayerGun_DamageRight:
		return m_CurrentAlternateFiringModeProgressionData->Damage = Calculate(m_CurrentAlternateFiringModeProgressionData->Damage, Value, ModificationType);
	case EStats::PlayerGun_PoiseDamageLeft:
		return m_CurrentPrimaryFiringModeProgressionData->PoiseDamage = Calculate(m_CurrentPrimaryFiringModeProgressionData->PoiseDamage, Value, ModificationType);
	case EStats::PlayerGun_PoiseDamageRight:
		return m_CurrentAlternateFiringModeProgressionData->PoiseDamage = Calculate(m_CurrentAlternateFiringModeProgressionData->PoiseDamage, Value, ModificationType);
	case EStats::PlayerGun_CriticalRateLeft:
		return m_CurrentPrimaryFiringModeDefaultData->CriticalRate = Calculate(m_CurrentPrimaryFiringModeDefaultData->CriticalRate, Value, ModificationType);
	case EStats::PlayerGun_CriticalRateRight:
		return m_CurrentAlternateFiringModeDefaultData->CriticalRate = Calculate(m_CurrentAlternateFiringModeDefaultData->CriticalRate, Value, ModificationType);
	case EStats::PlayerGun_CriticalMultiplierLeft:
		return m_CurrentPrimaryFiringModeDefaultData->CriticalMultiplier = Calculate(m_CurrentPrimaryFiringModeDefaultData->CriticalMultiplier, Value, ModificationType);
	case EStats::PlayerGun_CriticalMultiplierRight:
		return m_CurrentAlternateFiringModeDefaultData->CriticalMultiplier = Calculate(m_CurrentAlternateFiringModeDefaultData->CriticalMultiplier, Value, ModificationType);
	case EStats::PlayerGun_BaseDamageOnStunnedMultiplier:
		return m_BaseStunDamageMultiplier = Calculate(m_BaseStunDamageMultiplier, Value, ModificationType);
	case EStats::PlayerGun_PrimaryDamageOnStunnedMultiplier:
		return m_CurrentPrimaryFiringModeDefaultData->StunDamageMultiplier = Calculate(m_CurrentPrimaryFiringModeDefaultData->StunDamageMultiplier, Value, ModificationType);
	case EStats::PlayerGun_AltDamageOnStunnedMultiplier:
		return m_CurrentAlternateFiringModeDefaultData->StunDamageMultiplier = Calculate(m_CurrentAlternateFiringModeDefaultData->StunDamageMultiplier, Value, ModificationType);
	}
	return Super::Modify(StatToModify, ModificationType, Value);
}

float UGunComponent::GetValue(EStats StatToGet)
{
	switch (StatToGet)
	{
	case EStats::PlayerGun_FireRateLeft: return m_CurrentPrimaryFiringModeProgressionData->FireRate;
	case EStats::PlayerGun_FireRateRight: return m_CurrentAlternateFiringModeProgressionData->FireRate;
	case EStats::PlayerGun_ReloadTime: return m_ReloadTime;
	case EStats::PlayerGun_MaxAmmo: return m_MaxAmmo;
	case EStats::PlayerGun_CurrentAmmo: return m_CurrentAmmoCapacity;
	case EStats::PlayerGun_AmmoConsumptionLeft:	return m_PrimaryFireAmmoConsumption;
	case EStats::PlayerGun_AmmoConsumptionRight: return m_AlternateFireAmmoConsumption;
	case EStats::PlayerGun_DamageLeft: return m_CurrentPrimaryFiringModeProgressionData->Damage;
	case EStats::PlayerGun_DamageRight:	return m_CurrentAlternateFiringModeProgressionData->Damage;
	case EStats::PlayerGun_PoiseDamageLeft:	return m_CurrentPrimaryFiringModeProgressionData->PoiseDamage;
	case EStats::PlayerGun_PoiseDamageRight: return m_CurrentAlternateFiringModeProgressionData->PoiseDamage;
	case EStats::PlayerGun_CriticalRateLeft: return m_CurrentPrimaryFiringModeDefaultData->CriticalRate;
	case EStats::PlayerGun_CriticalRateRight: return m_CurrentAlternateFiringModeDefaultData->CriticalRate;
	case EStats::PlayerGun_CriticalMultiplierLeft: return m_CurrentPrimaryFiringModeDefaultData->CriticalMultiplier;
	case EStats::PlayerGun_CriticalMultiplierRight: return m_CurrentAlternateFiringModeDefaultData->CriticalMultiplier;
	case EStats::PlayerGun_BaseDamageOnStunnedMultiplier: return m_BaseStunDamageMultiplier;
	case EStats::PlayerGun_PrimaryDamageOnStunnedMultiplier: return m_CurrentPrimaryFiringModeDefaultData->StunDamageMultiplier;
	case EStats::PlayerGun_AltDamageOnStunnedMultiplier: return m_CurrentAlternateFiringModeDefaultData->StunDamageMultiplier;
 	}
	return Super::GetValue(StatToGet);
}
