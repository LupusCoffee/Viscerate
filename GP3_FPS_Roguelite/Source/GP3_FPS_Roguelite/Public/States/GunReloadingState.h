#pragma once

#include "CoreMinimal.h"
#include "PlayerStateBase.h"
#include "GunReloadingState.generated.h"

class UGunStateMachine;

UCLASS()
class GP3_FPS_ROGUELITE_API UGunReloadingState : public UEntityStateBase
{
	GENERATED_BODY()
	
public:
	UGunReloadingState(const FObjectInitializer& ObjectInitializer) : UEntityStateBase(ObjectInitializer){}
	virtual void InitState(UStateMachineBase* StateMachine, UObject* StateMachineOwner, bool* StateMachineBoolToBeUpdated) override;
	void EnterState() override;
	void ExitState() override;

protected:
	UFUNCTION(BlueprintCallable)
	void OnReloadingEnded();

	UFUNCTION()
	void OnNewMagInserted();
	

private:
	UPROPERTY()
	TObjectPtr<UGunStateMachine> m_GunStateMachine;
	UPROPERTY()
	TObjectPtr<UGunComponent> m_GunComponent;

	FTimerHandle m_ReloadingTimerHandle;
};


