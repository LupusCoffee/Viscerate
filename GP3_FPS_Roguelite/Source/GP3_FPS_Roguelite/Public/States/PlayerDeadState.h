#pragma once

#include "CoreMinimal.h"
#include "PlayerStateBase.h"
#include "PlayerDeadState.generated.h"

UCLASS()
class GP3_FPS_ROGUELITE_API UPlayerDeadState : public UPlayerStateBase
{
	GENERATED_BODY()
	
	virtual void EnterState() override;
	virtual void ExitState() override;
};


