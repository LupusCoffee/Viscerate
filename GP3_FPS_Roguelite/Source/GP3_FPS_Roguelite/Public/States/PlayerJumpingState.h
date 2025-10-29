
#pragma once

#include "CoreMinimal.h"
#include "PlayerStateBase.h"
#include "PlayerJumpingState.generated.h"

UCLASS()
class GP3_FPS_ROGUELITE_API UPlayerJumpingState : public UPlayerStateBase
{
	GENERATED_BODY()

public:
	UPlayerJumpingState(const FObjectInitializer& ObjectInitializer) : UPlayerStateBase(ObjectInitializer){}
	virtual void InitState(UStateMachineBase* StateMachine, bool* bPlayerStateMachineBoolToBeUpdated, UCharacterMovementComponent* CharacterMovement) override;
	void EnterState() override;
	virtual void UpdateState(float DeltaTime) override;
	void ExitState() override;

protected:
	UFUNCTION()
	void OnJumpEnded(const FHitResult& Hit);
};


