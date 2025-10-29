#include "Projectiles/PlayerProjectile.h"

#include "Components/SphereComponent.h"


APlayerProjectile::APlayerProjectile()
{
	PrimaryActorTick.bCanEverTick = true;
}

void APlayerProjectile::Init(float BaseDamage, float PoiseDamage, float Range, float BaseStunnedDamageMultiplier,
                             float StunDamageMultiplierForFiringMode,
                             float CriticalRate, float CriticalMultiplier, AActor* Shooter, EFiringMode FiringMode)
{
	Super::Init(BaseDamage, PoiseDamage, BaseStunnedDamageMultiplier, Range, Shooter);
	m_StunDamageMultiplierForFiringMode = StunDamageMultiplierForFiringMode;
	m_CriticalRate = CriticalRate;
	m_CriticalMultiplier = CriticalMultiplier;
	m_FiringMode = FiringMode;
}

void APlayerProjectile::BeginPlay()
{
	Super::BeginPlay();
	SubscribeToBeginOverlapEvent();
}

void APlayerProjectile::SubscribeToBeginOverlapEvent()
{
	if (m_CollisionComponent)
		m_CollisionComponent->OnComponentBeginOverlap.AddDynamic(this, &APlayerProjectile::OnProjectileOverlappedActor);
}

void APlayerProjectile::OnProjectileOverlappedActor(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
                                                    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
                                                    bool bFromSweep, const FHitResult& SweepResult)
{
	Super::OnProjectileOverlappedActor(OverlappedComp, OtherActor, OtherComp, OtherBodyIndex, bFromSweep, SweepResult);


	if (OverlappedStatHandler) m_GameState->GetDelegateData()->GetOnTargetHitWithProjectileDelegate()->Broadcast(
		OverlappedStatHandler, m_FiringMode);
	
	switch (m_FiringMode)
	{
	case EFiringMode::Primary: m_HitType = EHitType::PrimaryProj;
		break;
	case EFiringMode::Alternate: m_HitType = EHitType::AlternateProj;
		break;
	}

	CalculateCriticalDamage();
	CalculateStunnedDamage();
	DealDamage();
	CheckForMaxNumberOfEnemiesOverlapped();
}

void APlayerProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void APlayerProjectile::DealDamage()
{
	if (!b_CanDealDamageToCurrentEnemy)
		return;

	if (m_TargetHealthComponent)
	{
		m_TargetHealthComponent->DamageWithType(m_BaseDamage, b_ProjectileDealtCriticalDamage,
		                                        b_ProjectileDealtWeakpointDamage, m_Shooter, m_HitType);
	}
	if (m_TargetPoiseComponent) m_TargetPoiseComponent->Damage(m_PoiseDamage);
}

void APlayerProjectile::CalculateCriticalDamage()
{
	if (!b_CanDealDamageToCurrentEnemy)
		return;

	if (FMath::RandRange(0.0f, 1.0f) < m_CriticalRate)
	{
		b_ProjectileDealtCriticalDamage = true;

		//broadcast based on m_HitType
		m_GameState->GetDelegateData()->GetOnCriticalDamageDealtDelegate()->Broadcast();
		UStatHandlerComponent* ShooterStatHandler = m_Shooter->GetComponentByClass<UStatHandlerComponent>();
		if (OverlappedStatHandler && ShooterStatHandler)
		{
			m_GameState->GetDelegateData()->GetOnTargetCriticalHitWithAnyProjectileDelegate()->
			             Broadcast(ShooterStatHandler, OverlappedStatHandler);
			switch (m_HitType)
			{
			case EHitType::PrimaryProj:
				m_GameState->GetDelegateData()->GetOnTargetCriticalHitWithPrimaryProjectileDelegate()->
				             Broadcast(ShooterStatHandler, OverlappedStatHandler);
				break;
			case EHitType::AlternateProj:
				m_GameState->GetDelegateData()->GetOnTargetCriticalHitWithAlternateProjectileDelegate()->
				             Broadcast(ShooterStatHandler, OverlappedStatHandler);
				break;
			}
		}

		m_BaseDamage *= m_CriticalMultiplier;
		m_PoiseDamage *= m_CriticalMultiplier;
	}
}

void APlayerProjectile::CalculateStunnedDamage()
{
	if (!b_CanDealDamageToCurrentEnemy)
		return;

	if (b_ProjectileDealtStunnedDamage)
		m_BaseDamage *= m_StunDamageMultiplierForFiringMode;
}
