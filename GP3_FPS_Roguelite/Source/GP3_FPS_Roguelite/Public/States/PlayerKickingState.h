// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PlayerStateBase.h"
#include "UObject/Object.h"
#include "PlayerKickingState.generated.h"

UCLASS()
class GP3_FPS_ROGUELITE_API UPlayerKickingState : public UPlayerStateBase
{
	GENERATED_BODY()

public:
	virtual void InitState(UStateMachineBase* StateMachine, bool* bPlayerStateMachineBoolToBeUpdated,
		UCharacterMovementComponent* CharacterMovement) override;
	virtual void EnterState() override;
	virtual void UpdateState(float DeltaTime) override;
	virtual void ExitState() override;

protected:
	UFUNCTION()
	void OnKickingEnded();
	UFUNCTION()
	void OnMeleeKickLanded();
	UFUNCTION()
	void TryTraceAndDealDamage(FHitResult HitResult);
	
private:
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> m_MeleeFootStaticMesh;
	UPROPERTY()
	TMap<AActor*, AActor*> m_EnemiesHit;

	FVector m_TraceStart;
	FVector m_TraceEnd;
	TArray<FHitResult> m_HitResults;
};
