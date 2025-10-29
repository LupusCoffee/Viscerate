#include "StateMachines/PlayerStateMachine.h"
#include "PlayerCharacter.h"
#include "States/PlayerDeadState.h"
#include "States/PlayerIdleState.h"
#include "States/PlayerJumpingState.h"
#include "States/PlayerKickingState.h"
#include "States/PlayerRunningState.h"

void UPlayerStateMachine::InitStateMachine(AActor* Owner)
{
	Super::InitStateMachine(Owner);
	m_PlayerOwner = Cast<APlayerCharacter>(Owner);
	AddStates();
	m_CurrentState = m_StateObjects[UPlayerIdleState::StaticClass()];
	m_CurrentState->EnterState();
}

void UPlayerStateMachine::AddStates()
{
	Super::AddStates();
	InitializeNewState(UPlayerIdleState::StaticClass(), &m_bIsIdle, m_PlayerOwner->GetCharacterMovementComponent());
	InitializeNewState(UPlayerRunningState::StaticClass(), &m_bIsRunning, m_PlayerOwner->GetCharacterMovementComponent());
	InitializeNewState(UPlayerJumpingState::StaticClass(), &m_bIsJumping, m_PlayerOwner->GetCharacterMovementComponent());
	InitializeNewState(UPlayerKickingState::StaticClass(), &m_bIsKicking, m_PlayerOwner->GetCharacterMovementComponent());
	InitializeNewState(UPlayerDeadState::StaticClass(), &m_bIsDead, m_PlayerOwner->GetCharacterMovementComponent());
}

void UPlayerStateMachine::InitializeNewState(UClass* StateClass, bool* bPlayerStateMachineBoolToBeUpdated,
	UCharacterMovementComponent* CharacterMovement)
{
	UPlayerStateBase* NewState = NewObject<UPlayerStateBase>(this, StateClass);
	NewState->InitState(this, bPlayerStateMachineBoolToBeUpdated, CharacterMovement);
	m_StateObjects.Add(StateClass, NewState);
}

bool UPlayerStateMachine::GetIsIdle()
{
	return m_bIsIdle;
}

bool UPlayerStateMachine::GetIsRunning()
{
	return m_bIsRunning;
}

bool UPlayerStateMachine::GetIsJumping()
{
	return m_bIsJumping;
}

bool UPlayerStateMachine::GetIsDead()
{
	return m_bIsDead;
}

bool UPlayerStateMachine::GetIsKicking()
{
	return m_bIsKicking;
}

APlayerCharacter* UPlayerStateMachine::GetPlayerOwner()
{
	return m_PlayerOwner;
}
