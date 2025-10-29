#pragma once

#include "CoreMinimal.h"
#include "PlayerStateBase.h"
#include "GunIdleState.generated.h"

UCLASS()
class GP3_FPS_ROGUELITE_API UGunIdleState : public UEntityStateBase
{
	GENERATED_BODY()

public:
	UGunIdleState(const FObjectInitializer& ObjectInitializer) : UEntityStateBase(ObjectInitializer){}
	virtual void InitState(UStateMachineBase* StateMachine, UObject* StateMachineOwner, bool* StateMachineBoolToBeUpdated) override;
	void EnterState() override;
	void ExitState() override;

private:
	UPROPERTY()
	TObjectPtr<UGunComponent> m_GunComponent;
	UPROPERTY()
	TObjectPtr<UDelegateData> m_DelegateData;
};
