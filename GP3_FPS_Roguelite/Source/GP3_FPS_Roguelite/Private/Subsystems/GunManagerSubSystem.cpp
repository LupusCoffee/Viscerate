#include "Subsystems/GunManagerSubSystem.h"
#include "RogueliteGameInstance.h"
#include "DataAssets/GunData.h"
#include "Components/GunComponent.h"

void UGunManagerSubSystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	m_GameInstance = Cast<URogueliteGameInstance>(GetGameInstance());
	m_GunDataAsset = m_GameInstance->GetGunData();
	m_CurrentPrimaryFiringModeDefaultData = NewObject<UDefaultDataForFiringModeObject>();
	m_CurrentAlternateFiringModeDefaultData = NewObject<UDefaultDataForFiringModeObject>();
	InitializeGunInformation();
	ResetToDefaultWeapon();
}

void UGunManagerSubSystem::Deinitialize()
{
	Super::Deinitialize();
	FWorldDelegates::OnWorldCleanup.RemoveAll(this);
}

void UGunManagerSubSystem::SubscribeToDelegates()
{
	if (m_CurrentLevelGameState == nullptr) return;
	m_CurrentLevelGameState->GetDelegateData()->GetOnModuleConsumedDelegate()
						   ->AddDynamic(this, &UGunManagerSubSystem::UpdateGunLevelData);
	m_CurrentLevelGameState->GetDelegateData()->GetOnPlayerSelectedEvolutionDelegate()
						   ->AddDynamic(this, &UGunManagerSubSystem::OnPlayerSelectedEvolution);
	m_CurrentLevelGameState->GetDelegateData()->GetOnPlayerDiedDelegate()
						   ->AddDynamic(this, &UGunManagerSubSystem::OnPlayerDied);
}

void UGunManagerSubSystem::UnsubscribeFromDelegates()
{
	if (m_CurrentLevelGameState == nullptr) return;
	m_CurrentLevelGameState->GetDelegateData()->GetOnModuleConsumedDelegate()
						   ->RemoveDynamic(this, &UGunManagerSubSystem::UpdateGunLevelData);
	m_CurrentLevelGameState->GetDelegateData()->GetOnPlayerSelectedEvolutionDelegate()
						   ->RemoveDynamic(this, &UGunManagerSubSystem::OnPlayerSelectedEvolution);
	m_CurrentLevelGameState = nullptr;
	m_CurrentLevelGameState->GetDelegateData()->GetOnPlayerDiedDelegate()
					   ->RemoveDynamic(this, &UGunManagerSubSystem::OnPlayerDied);
}

void UGunManagerSubSystem::UpdateGunManagerWithNewGameStateReference(ARoguelikeGameState* GameState)
{
	if (GameState == nullptr) return;
	m_CurrentLevelGameState = GameState;
	SubscribeToDelegates();
}

void UGunManagerSubSystem::UpdateGunManagerWithNewGunComponentReference(UGunComponent* GunComponent)
{
	if (GunComponent == nullptr) return;
	m_PlayerGunComponent = GunComponent;
}

UGunStatData* UGunManagerSubSystem::GetStatDataForWeapon()
{
	if (m_CurrentWeaponStatData == nullptr)
		RefreshWeaponStatData();
	return m_CurrentWeaponStatData;
}

UDefaultDataForFiringModeObject* UGunManagerSubSystem::GetDefaultDataForPrimaryFiringMode()
{
	return m_CurrentPrimaryFiringModeDefaultData;
}

UDefaultDataForFiringModeObject* UGunManagerSubSystem::GetDefaultDataForAlternateFiringMode()
{
	return m_CurrentAlternateFiringModeDefaultData;
}

UProgressionDataForFiringModeObject* UGunManagerSubSystem::GetProgressionDataForPrimaryFiringMode()
{
	return m_CurrentPrimaryFiringModeProgressionData[m_CurrentPlayerWeaponClassLevel];
}

UProgressionDataForFiringModeObject* UGunManagerSubSystem::GetProgressionDataForAlternateFiringMode()
{
	return m_CurrentAlternateFiringModeProgressionData[m_CurrentPlayerWeaponClassLevel];
}

bool UGunManagerSubSystem::PlayerWeaponReachedMaxLevel()
{
	return m_CurrentPlayerWeaponLevel == m_GunDataAsset->m_WeaponMaxLevel;
}

int32 UGunManagerSubSystem::GetPlayerWeaponLevel()
{
	return m_CurrentPlayerWeaponLevel;
}

int32 UGunManagerSubSystem::GetPlayerWeaponClassLevel()
{
	return m_CurrentPlayerWeaponClassLevel;
}

void UGunManagerSubSystem::EquipGun(EGunType GunType)
{
	if (GunType == Pistol)
		m_CurrentPlayerWeaponLevel = 1;
	else
		m_CurrentPlayerWeaponLevel = 5;

	OnPlayerSelectedEvolution(GunType);
}

void UGunManagerSubSystem::UpdateGunLevelData()
{
	if (m_CurrentPlayerWeaponLevel == m_GunDataAsset->m_WeaponMaxLevel)
		return;

	m_CurrentPlayerWeaponLevel++;
	m_CurrentPlayerWeaponClassLevel++;

	GEngine->AddOnScreenDebugMessage(1, 1, FColor::Green,
	                                 FString::Printf(TEXT("Current Weapon Level: %d, Current Class Level: %d"),
	                                                 m_CurrentPlayerWeaponLevel, m_CurrentPlayerWeaponClassLevel));

	if (m_CurrentPlayerWeaponClassLevel > m_CurrentWeaponStatData->m_PrimaryFiringModeProgressionLevelArray.Num() - 1 ||
		m_CurrentPlayerWeaponClassLevel > m_CurrentWeaponStatData->m_AlternateFiringModeProgressionLevelArray.Num() - 1)
	{
		m_CurrentPlayerWeaponClassLevel = 0;
		m_CurrentLevelGameState->GetDelegateData()->GetOnGunLevelCapReachedDelegate()->Broadcast(m_CurrentGunType);
	}

	m_PlayerGunComponent->UpgradeGun();
}

void UGunManagerSubSystem::OnPlayerSelectedEvolution(EGunType GunType)
{
	m_CurrentGunType = GunType;
	m_CurrentPlayerWeaponClassLevel = 0;
	RefreshWeaponStatData();
	ReloadGunData();
	m_PlayerGunComponent->OnPlayerSelectedEvolution();
}

void UGunManagerSubSystem::OnPlayerDied()
{
	ResetToDefaultWeapon();
}

void UGunManagerSubSystem::RefreshWeaponStatData()
{
	m_CurrentWeaponStatData = m_GunInformation[m_CurrentGunType];
}

void UGunManagerSubSystem::InitializeGunInformation()
{
	for (TSubclassOf<UGunStatData> GunStats : m_GunDataAsset->m_WeaponData)
	{
		UGunStatData* StatData = NewObject<UGunStatData>(this, GunStats);
		m_GunInformation.Add(StatData->m_GunType, StatData);
	}
}

void UGunManagerSubSystem::ResetToDefaultWeapon()
{
	m_CurrentPlayerWeaponClassLevel = 0;
	m_CurrentPlayerWeaponLevel = 1;
	m_CurrentGunType = Pistol;
	RefreshWeaponStatData();
	ReloadGunData();
}

void UGunManagerSubSystem::ReloadGunData()
{
	LoadDefaultDataForFiringMode(m_CurrentPrimaryFiringModeDefaultData,
	                             m_CurrentWeaponStatData->m_PrimaryFiringModeDefaultData);
	LoadDefaultDataForFiringMode(m_CurrentAlternateFiringModeDefaultData,
	                             m_CurrentWeaponStatData->m_AlternateFiringModeDefaultData);

	LoadProgressionData(m_CurrentPrimaryFiringModeProgressionData,
	                    m_CurrentWeaponStatData->m_PrimaryFiringModeProgressionLevelArray);
	LoadProgressionData(m_CurrentAlternateFiringModeProgressionData,
	                    m_CurrentWeaponStatData->m_AlternateFiringModeProgressionLevelArray);
}

void UGunManagerSubSystem::LoadDefaultDataForFiringMode(UDefaultDataForFiringModeObject* DefaultFiringModeObject,
                                                        const FFiringModeDefaultData& DefaultFiringModeStruct)
{
	DefaultFiringModeObject->ProjectileToBeFired = DefaultFiringModeStruct.ProjectileToBeFired;
	DefaultFiringModeObject->AmmoConsumption = DefaultFiringModeStruct.AmmoConsumption;
	DefaultFiringModeObject->CriticalRate = DefaultFiringModeStruct.CriticalRate;
	DefaultFiringModeObject->CriticalMultiplier = DefaultFiringModeStruct.CriticalMultiplier;
	DefaultFiringModeObject->StunDamageMultiplier = DefaultFiringModeStruct.StunDamageMultiplier;
	DefaultFiringModeObject->Range = DefaultFiringModeStruct.Range;
}

void UGunManagerSubSystem::LoadProgressionData(TArray<UProgressionDataForFiringModeObject*>& ProgressionDataObject,
                                               TArray<FFiringModeProgressionData> ProgressionDataStructArray)
{
	ProgressionDataObject.Empty();
	ProgressionDataObject.SetNum(ProgressionDataStructArray.Num());
	for (int32 i = 0; i < ProgressionDataStructArray.Num(); i++)
	{
		ProgressionDataObject[i] = NewObject<UProgressionDataForFiringModeObject>();
		ProgressionDataObject[i]->Damage = ProgressionDataStructArray[i].Damage;
		ProgressionDataObject[i]->PoiseDamage = ProgressionDataStructArray[i].PoiseDamage;
		ProgressionDataObject[i]->FireRate = ProgressionDataStructArray[i].FireRate;
		ProgressionDataObject[i]->GridCapacity = ProgressionDataStructArray[i].GridCapacity;
	}
}
