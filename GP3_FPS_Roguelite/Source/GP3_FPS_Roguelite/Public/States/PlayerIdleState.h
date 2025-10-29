#pragma once

#include "CoreMinimal.h"
#include "PlayerStateBase.h"
#include "PlayerIdleState.generated.h"

UCLASS()
class GP3_FPS_ROGUELITE_API UPlayerIdleState : public UPlayerStateBase
{
	GENERATED_BODY()

public:
	UPlayerIdleState(const FObjectInitializer& ObjectInitializer) : UPlayerStateBase(ObjectInitializer){}
	void EnterState() override;
	void ExitState() override;
};


