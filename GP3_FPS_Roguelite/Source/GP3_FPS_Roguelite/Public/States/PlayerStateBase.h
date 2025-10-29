#pragma once

#include "CoreMinimal.h"
#include "PlayerCharacter.h"
#include "EntityStateBase.h"
#include "PlayerStateBase.generated.h"

class UPlayerStateMachine;

UCLASS()
class GP3_FPS_ROGUELITE_API UPlayerStateBase : public UEntityStateBase
{
	GENERATED_BODY()
public:
	UPlayerStateBase(const FObjectInitializer& ObjectInitializer) : UEntityStateBase(ObjectInitializer){}
	virtual void InitState(UStateMachineBase* StateMachine, bool* bPlayerStateMachineBoolToBeUpdated, UCharacterMovementComponent* CharacterMovement);
	virtual void EnterState() override;
	virtual void ExitState() override;
	
protected:
	UPROPERTY()
	TObjectPtr<UPlayerStateMachine> m_PlayerStateMachine;
	UPROPERTY()
	TObjectPtr<APlayerCharacter> m_PlayerStateMachineOwner;
	UPROPERTY()
	TObjectPtr<UCharacterMovementComponent> m_CharacterMovement;
};
