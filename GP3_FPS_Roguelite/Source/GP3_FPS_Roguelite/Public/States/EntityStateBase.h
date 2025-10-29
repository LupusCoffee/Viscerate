#pragma once

#include "CoreMinimal.h"
#include "StateMachines/StateMachineBase.h"
#include "UObject/Object.h"
#include "EntityStateBase.generated.h"

class APlayerCharacter;

UCLASS()
class GP3_FPS_ROGUELITE_API UEntityStateBase : public UObject
{
	GENERATED_BODY()

public:
	UEntityStateBase(const FObjectInitializer& ObjectInitializer){}
	virtual void InitState(UStateMachineBase* StateMachine, UObject* StateMachineOwner, bool* StateMachineBoolToBeUpdated);
	virtual void EnterState();
	virtual void UpdateState(float DeltaTime);
	virtual void ExitState();

protected:
	UPROPERTY()
	TObjectPtr<UStateMachineBase> m_StateMachine;
	UPROPERTY()
	TObjectPtr<UObject> m_StateMachineObjectOwner;

	bool* m_bStateBoolToBeUpdated;
};
