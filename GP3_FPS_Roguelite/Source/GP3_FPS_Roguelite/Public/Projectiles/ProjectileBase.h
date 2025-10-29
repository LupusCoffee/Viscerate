#pragma once

#include "CoreMinimal.h"
#include "Components/HealthComponent.h"
#include "Components/PoiseComponent.h"
#include "UObject/Object.h"
#include "ProjectileBase.generated.h"

class UStatHandlerComponent;
class ARoguelikeGameState;
class USphereComponent;
class UProjectileMovementComponent;

UCLASS()
class GP3_FPS_ROGUELITE_API AProjectileBase : public AActor
{
	GENERATED_BODY()

public:
	AProjectileBase();
	UFUNCTION(BlueprintCallable) virtual void Init(float BaseDamage, float PoiseDamage,
		float BaseStunDamageMultiplier, float Range, AActor* Shooter);
	
protected:
	UPROPERTY(EditAnywhere, Category = "Damage Stats") float m_BaseDamage = 10;
	UPROPERTY(EditAnywhere, Category = "Damage Stats") float m_PoiseDamage = 10;
	UPROPERTY(EditAnywhere, Category = "Damage Stats") float m_WeakpointPoiseDamageMultiplier = 1.5f;
	UPROPERTY(EditAnywhere, Category = "Damage Stats") float m_WeakpointBaseDamageMultiplier = 1.5f;
	UPROPERTY(EditAnywhere, Category = "Range Stats") float m_Range = 1000;
	UPROPERTY() TObjectPtr<ARoguelikeGameState> m_GameState;
	UPROPERTY() UStatHandlerComponent* OverlappedStatHandler;
	
	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<UProjectileMovementComponent> m_ProjectileMovementComponent;
	UPROPERTY()
	TObjectPtr<USphereComponent> m_CollisionComponent;
	UPROPERTY()
	TObjectPtr<UHealthComponent> m_TargetHealthComponent;
	UPROPERTY()
	TObjectPtr<UPoiseComponent> m_TargetPoiseComponent;   
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Max Number of Enemies Damaged by this Projectile")
	int32 m_MaxActorsToOverlap = 1;
	UPROPERTY()
	TMap<UHealthComponent*, int32> m_EnemyList;
	UPROPERTY()
	AActor* m_Shooter;
	UPROPERTY()
	TObjectPtr<AActor> m_CurrentlyOverlappedEnemy;
	
	int32 m_CurrentNumberOfActorsOverlapped = 0;
	float m_LifeTime;
	float m_CurrentLifeTick = 0;
	float m_BaseStunDamageMultiplier = 1.0f;
	bool b_ProjectileDealtCriticalDamage = false;
	bool b_ProjectileDealtWeakpointDamage = false;
	bool b_ProjectileDealtStunnedDamage = false;
	bool b_CanDealDamageToCurrentEnemy = true;
	const FName m_WeakpointTag = "Weakpoint";

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void DealDamage();
	virtual void CheckForMaxNumberOfEnemiesOverlapped();
	virtual void SubscribeToBeginOverlapEvent();
	virtual void OnProjectileOverlappedActor(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
								int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	virtual bool ProjectileCannotHitEnemyOnOverlap();

	UFUNCTION(BlueprintImplementableEvent)
	void InitiateDestruction();

private:
	UPROPERTY()
	TObjectPtr<UHealthComponent> m_ShooterHealthComponent;
	UPROPERTY()
	TMap<AActor*, AActor*> m_EnemiesHit;
};
