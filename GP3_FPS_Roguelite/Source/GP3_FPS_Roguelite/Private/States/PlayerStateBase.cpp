#include "States/PlayerStateBase.h"
#include "StateMachines/PlayerStateMachine.h"


void UPlayerStateBase::InitState(UStateMachineBase* StateMachine, bool* bPlayerStateMachineBoolToBeUpdated,
	UCharacterMovementComponent* CharacterMovement)
{
	Super::InitState(StateMachine, StateMachine->GetOwner(), bPlayerStateMachineBoolToBeUpdated);
	m_PlayerStateMachine = Cast<UPlayerStateMachine>(StateMachine);
	m_PlayerStateMachineOwner = Cast<APlayerCharacter>(m_StateMachine->GetOwner());
	m_CharacterMovement = CharacterMovement;
}

void UPlayerStateBase::EnterState()
{
	Super::EnterState();
}

void UPlayerStateBase::ExitState()
{
	Super::ExitState();
}
