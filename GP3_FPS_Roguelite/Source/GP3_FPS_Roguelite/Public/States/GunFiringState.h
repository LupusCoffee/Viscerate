#pragma once

#include "CoreMinimal.h"
#include "PlayerStateBase.h"
#include "Projectiles/ProjectileBase.h"
#include "GunFiringState.generated.h"

class UGunStateMachine;
class APlayerProjectile;

UCLASS()
class GP3_FPS_ROGUELITE_API UGunFiringState : public UEntityStateBase
{
	GENERATED_BODY()

public:
	UGunFiringState(const FObjectInitializer& ObjectInitializer) : UEntityStateBase(ObjectInitializer){}
	virtual void InitState(UStateMachineBase* StateMachine, UObject* StateMachineOwner, bool* StateMachineBoolToBeUpdated) override;
	void EnterState() override;
	void ExitState() override;

protected:
	void OnFiringEnded();

	UFUNCTION(BlueprintCallable)
	void FireProjectile();

private:
	UPROPERTY()
	TObjectPtr<UGunStateMachine> m_GunStateMachine;
	UPROPERTY()
	TObjectPtr<USkeletalMeshComponent> m_GunSkeletalMesh;
	UPROPERTY()
	TObjectPtr<UGunComponent> m_GunComponent;
	UPROPERTY()
	TObjectPtr<APlayerProjectile> m_ProjectileActor;
	UPROPERTY()
	TArray<UNiagaraComponent*> m_NiagaraSystemComponentArray;

	FVector m_ProjectileSpawnPoint;
	FTimerHandle FiringTimerHandle;
	const FName m_BulletTrailTagName = "BulletTrail";
	const FName m_BulletImpactTagName = "BulletImpact";
};


