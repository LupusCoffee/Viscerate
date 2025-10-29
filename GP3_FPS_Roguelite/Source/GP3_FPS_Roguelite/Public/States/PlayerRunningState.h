#pragma once

#include "CoreMinimal.h"
#include "MainCharacterController.h"
#include "PlayerStateBase.h"
#include "PlayerRunningState.generated.h"

UCLASS()
class GP3_FPS_ROGUELITE_API UPlayerRunningState : public UPlayerStateBase
{
	GENERATED_BODY()

public:
	UPlayerRunningState(const FObjectInitializer& ObjectInitializer) : UPlayerStateBase(ObjectInitializer){}
	void InitState(UStateMachineBase* OwnerStateMachine, bool* bStateMachineBoolToBeUpdated,
		UCharacterMovementComponent* CharacterMovement) override;
	void EnterState() override;
	void UpdateState(float DeltaTime) override;
	void ExitState() override;

protected:
	UFUNCTION()
	void OnLanded(const FHitResult& Hit);
private:
	UPROPERTY()
	TObjectPtr<AMainCharacterController> m_PlayerController;
	FVector m_MovementVector;

};


