#pragma once

#include "CoreMinimal.h"
#include "StateMachines/StateMachineBase.h"
#include "UObject/Object.h"
#include "StateBase.generated.h"

UCLASS()
class GP3_FPS_ROGUELITE_API UStateBase : public UObject
{
	GENERATED_BODY()

public:
	UStateBase(const FObjectInitializer& ObjectInitializer){}
	virtual void EnterState();
	virtual void UpdateState(float DeltaTime);
	virtual void ExitState();
};
