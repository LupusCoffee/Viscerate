#include "StateMachines/GunStateMachine.h"

#include "States/GunIdleState.h"
#include "States/GunReloadingState.h"
#include "States/GunFiringState.h"

void UGunStateMachine::InitGunStateMachine(EFiringMode FiringMode, EVFXType BulletTrailVFXEnumType, EVFXType BulletImpactVFXEnumType,
	UActorComponent* Owner, UDefaultDataForFiringModeObject* DefaultStats,
	UProgressionDataForFiringModeObject* ProgressionStats)
{
	Super::InitStateMachine(Owner->GetOwner());
	
	m_ComponentOwner = Cast<UGunComponent>(Owner);
	m_OwnerStatHandler = Owner->GetOwner()->GetComponentByClass<UStatHandlerComponent>();
	m_FiringMode = FiringMode;
	m_BulletTrailVFXEnumType = BulletTrailVFXEnumType;
	m_BulletImpactVFXEnumType = BulletImpactVFXEnumType;
	m_DefaultStats = DefaultStats;
	m_DefaultFireRate = ProgressionStats->FireRate;
	m_DefaultReloadTime = m_ComponentOwner->GetReloadTime();
	m_ProgressionStats = ProgressionStats;
	AddStates();
	m_CurrentState = m_StateObjects[UGunIdleState::StaticClass()];
	m_CurrentState->EnterState();
}

void UGunStateMachine::UpdateWithNewDefaultValues(UDefaultDataForFiringModeObject* DefaultStats,
	UProgressionDataForFiringModeObject* ProgressionStats)
{
	m_DefaultStats = DefaultStats;
	m_ProgressionStats = ProgressionStats;
	m_DefaultFireRate = ProgressionStats->FireRate;
	m_DefaultReloadTime = m_ComponentOwner->GetReloadTime();
}

UGunComponent* UGunStateMachine::GetComponentOwner()
{
	return m_ComponentOwner;
}

UStatHandlerComponent* UGunStateMachine::TryGetOwnerStatHandler()
{
	return m_OwnerStatHandler;
}

bool UGunStateMachine::IsIdle()
{
	return bIsIdle;
}

bool UGunStateMachine::IsShooting()
{
	return bIsShooting;
}

bool UGunStateMachine::IsReloading()
{
	return bIsReloading;
}

void UGunStateMachine::AddStates()
{
	InitializeNewState(UGunIdleState::StaticClass(), &bIsIdle);
	InitializeNewState(UGunFiringState::StaticClass(), &bIsShooting);
	InitializeNewState(UGunReloadingState::StaticClass(), &bIsReloading);
}
