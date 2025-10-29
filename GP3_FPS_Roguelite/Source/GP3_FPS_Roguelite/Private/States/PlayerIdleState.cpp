#include "States/PlayerIdleState.h"

void UPlayerIdleState::EnterState()
{
	Super::EnterState();
	GEngine->AddOnScreenDebugMessage(1, 1, FColor::Red, FString::Printf(TEXT("Idle State")));
}

void UPlayerIdleState::ExitState()
{
	Super::ExitState();
}
