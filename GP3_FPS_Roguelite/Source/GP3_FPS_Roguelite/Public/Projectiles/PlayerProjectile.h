#pragma once

#include "CoreMinimal.h"
#include "PlayerCharacter.h"
#include "ProjectileBase.h"
#include "GameFramework/Actor.h"
#include "PlayerProjectile.generated.h"

UCLASS(BlueprintType, Blueprintable)
class GP3_FPS_ROGUELITE_API APlayerProjectile : public AProjectileBase
{
	GENERATED_BODY()

public:
	APlayerProjectile();
	virtual void Init(float BaseDamage, float PoiseDamage, float Range, float BaseStunnedDamageMultiplier,
		float StunDamageMultiplierForFiringMode,
		float CriticalRate, float CriticalMultiplier, AActor* Shooter, EFiringMode FiringMode);

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void DealDamage() override;
	virtual void SubscribeToBeginOverlapEvent() override;
	void CalculateCriticalDamage();
	void CalculateStunnedDamage();

	UFUNCTION()
	virtual void OnProjectileOverlappedActor(UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult) override;

	UPROPERTY()
	TObjectPtr<APlayerCharacter> m_PlayerInstigator;
	
	float m_StunDamageMultiplierForFiringMode = 1.0f;
	float m_CriticalRate = 0;
	float m_CriticalMultiplier = 1;
	TEnumAsByte<EFiringMode> m_FiringMode = EFiringMode::Primary;
	TEnumAsByte<EHitType> m_HitType = EHitType::PrimaryProj;
};
