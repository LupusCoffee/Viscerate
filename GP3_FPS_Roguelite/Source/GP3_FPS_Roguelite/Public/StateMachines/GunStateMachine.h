#pragma once

#include "CoreMinimal.h"
#include "StateMachineBase.h"
#include "Components/GunComponent.h"
#include "UObject/Object.h"
#include "GunStateMachine.generated.h"

UCLASS(BlueprintType)
class UGunStateMachine : public UStateMachineBase
{
	GENERATED_BODY()

private:
	bool bIsIdle;
	bool bIsShooting;
	bool bIsReloading;

protected:
	UPROPERTY()
	TObjectPtr<UGunComponent> m_ComponentOwner;
	UPROPERTY()
	UStatHandlerComponent* m_OwnerStatHandler = nullptr;
	
	virtual void AddStates() override;

public:
	void InitGunStateMachine(EFiringMode FiringMode, EVFXType BulletTrailVFXEnumType, EVFXType BulletImpactVFXEnumType,
		UActorComponent* Owner, UDefaultDataForFiringModeObject* DefaultStats,
		UProgressionDataForFiringModeObject* ProgressionStats);

	void UpdateWithNewDefaultValues(UDefaultDataForFiringModeObject* DefaultStats, UProgressionDataForFiringModeObject* ProgressionStats);
	
	
	UGunComponent* GetComponentOwner();
	UStatHandlerComponent* TryGetOwnerStatHandler();
	//TryGetOwnerStatHandler
	bool IsIdle();
	bool IsShooting();
	bool IsReloading();
	
	UPROPERTY()
	UDefaultDataForFiringModeObject* m_DefaultStats;

	UPROPERTY()
	UProgressionDataForFiringModeObject* m_ProgressionStats;
	
	float m_DefaultFireRate;
	float m_DefaultReloadTime;
	EFiringMode m_FiringMode;
	EVFXType m_BulletTrailVFXEnumType;
	EVFXType m_BulletImpactVFXEnumType;
};
