#include "States/GunReloadingState.h"
#include "StateMachines/GunStateMachine.h"
#include "States/GunIdleState.h"

void UGunReloadingState::InitState(UStateMachineBase* StateMachine, UObject* StateMachineOwner,
                                   bool* StateMachineBoolToBeUpdated)
{
	Super::InitState(StateMachine, StateMachineOwner, StateMachineBoolToBeUpdated);
	m_GunStateMachine = Cast<UGunStateMachine>(StateMachine);
	m_GunStateMachine->GetComponentOwner()->GetGameState()->GetDelegateData()->GetOnNewMagInsertedDelegate()
	->AddDynamic(this, &UGunReloadingState::OnNewMagInserted);
	m_GunComponent = m_GunStateMachine->GetComponentOwner();
}

void UGunReloadingState::EnterState()
{
	Super::EnterState();
	
	m_GunStateMachine->GetComponentOwner()->GetGameState()
	->GetDelegateData()->GetOnGunReloadStartedDelegate()
	->Broadcast(m_GunStateMachine->m_DefaultReloadTime/ m_GunStateMachine->GetComponentOwner()->GetReloadTime(),
		m_GunComponent->GetCurrentGunType());

	GetWorld()->GetTimerManager().SetTimer(m_ReloadingTimerHandle, this, &UGunReloadingState::OnReloadingEnded,
		m_GunStateMachine->GetComponentOwner()->GetReloadTime(),
		false);

	UStatHandlerComponent* PlayerStatHandler = m_GunStateMachine->TryGetOwnerStatHandler();
	
	if (PlayerStatHandler) m_GunStateMachine->GetComponentOwner()->GetGameState()->
	GetDelegateData()->GetOnReloadStart()->Broadcast(PlayerStatHandler);
}

void UGunReloadingState::ExitState()
{
	Super::ExitState();
	GetWorld()->GetTimerManager().ClearTimer(m_ReloadingTimerHandle);
}

void UGunReloadingState::OnReloadingEnded()
{
	m_StateMachine->SwitchState(UGunIdleState::StaticClass());
	m_GunStateMachine->GetComponentOwner()->GetGameState()->GetDelegateData()->GetOnGunReloadEndedDelegate()->Broadcast();
}

void UGunReloadingState::OnNewMagInserted()
{
	m_GunStateMachine->GetComponentOwner()->RefreshAmmoCapacity();

	UStatHandlerComponent* OwnerStatHandler = m_GunStateMachine->TryGetOwnerStatHandler();
	
	if (OwnerStatHandler) m_GunStateMachine->GetComponentOwner()->GetGameState()->
	GetDelegateData()->GetOnReloadEnd()->Broadcast(OwnerStatHandler);
	
	m_GunStateMachine->GetComponentOwner()->NotifyEveryoneOfMagCapacityChange();
}

