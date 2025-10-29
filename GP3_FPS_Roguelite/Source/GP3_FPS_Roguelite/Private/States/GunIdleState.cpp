#include "States/GunIdleState.h"

#include "StateMachines/GunStateMachine.h"

void UGunIdleState::InitState(UStateMachineBase* StateMachine, UObject* StateMachineOwner,
                              bool* StateMachineBoolToBeUpdated)
{
	Super::InitState(StateMachine, StateMachineOwner, StateMachineBoolToBeUpdated);
	m_GunComponent = Cast<UGunComponent>(Cast<UGunStateMachine>(StateMachine)->GetComponentOwner());
	m_DelegateData = Cast<ARoguelikeGameState>(GetWorld()->GetGameState())->GetDelegateData();
}

void UGunIdleState::EnterState()
{
	Super::EnterState();
	m_DelegateData->GetOnGunBecameIdleDelegate()->Broadcast();
}

void UGunIdleState::ExitState()
{
	Super::ExitState();
}
