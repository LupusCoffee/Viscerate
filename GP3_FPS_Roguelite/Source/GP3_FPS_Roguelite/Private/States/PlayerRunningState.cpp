#include "States/PlayerRunningState.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "StateMachines/PlayerStateMachine.h"
#include "States/PlayerIdleState.h"

void UPlayerRunningState::InitState(UStateMachineBase* OwnerStateMachine, bool* bPlayerStateMachineBoolToBeUpdated,
                                    UCharacterMovementComponent* CharacterMovement)
{
	Super::InitState(OwnerStateMachine, bPlayerStateMachineBoolToBeUpdated, CharacterMovement);
	m_PlayerController = Cast<AMainCharacterController>(Cast<ACharacter>(m_StateMachineObjectOwner)->GetController());
	m_PlayerStateMachineOwner->LandedDelegate.AddDynamic(this, &UPlayerRunningState::OnLanded);
}

void UPlayerRunningState::EnterState()
{
	Super::EnterState();
	GEngine->AddOnScreenDebugMessage(1, 1, FColor::Red, FString::Printf(TEXT("Running State")));
}

void UPlayerRunningState::UpdateState(float DeltaTime)
{
	Super::UpdateState(DeltaTime);
	m_PlayerStateMachineOwner->MovePlayer();
}

void UPlayerRunningState::ExitState()
{
	Super::ExitState();
}

void UPlayerRunningState::OnLanded(const FHitResult& Hit)
{
	m_PlayerStateMachineOwner->GetGameState()->GetDelegateData()->GetOnPlayerLandedDelegate()->Broadcast();
}


