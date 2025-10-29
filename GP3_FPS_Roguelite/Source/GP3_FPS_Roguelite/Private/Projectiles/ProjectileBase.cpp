#include "Projectiles/ProjectileBase.h"
#include "Components/SphereComponent.h"
#include "Core/RoguelikeGameState.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "StatModifierSystem/StatHandlerComponent.h"

AProjectileBase::AProjectileBase()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AProjectileBase::BeginPlay()
{
	Super::BeginPlay();
	
	m_ProjectileMovementComponent = FindComponentByClass<UProjectileMovementComponent>();
	m_GameState = Cast<ARoguelikeGameState>(GetWorld()->GetGameState());
	m_CollisionComponent = GetComponentByClass<USphereComponent>();
}

void AProjectileBase::Init(float BaseDamage, float PoiseDamage, float BaseStunDamageMultiplier, float Range, AActor* Shooter)
{
	m_BaseDamage = BaseDamage;
	m_PoiseDamage = PoiseDamage;
	m_BaseStunDamageMultiplier = BaseStunDamageMultiplier;
	m_Range = Range;
	m_LifeTime = Range / m_ProjectileMovementComponent->InitialSpeed;
	m_Shooter = Shooter;

	if (m_Shooter)
		m_ShooterHealthComponent = m_Shooter->FindComponentByClass<UHealthComponent>();
}

void AProjectileBase::SubscribeToBeginOverlapEvent(){}

void AProjectileBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (m_CurrentLifeTick > m_LifeTime)
	{
		InitiateDestruction();
	}
	
	m_CurrentLifeTick += DeltaTime;
}

void AProjectileBase::OnProjectileOverlappedActor(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	//Broadcast that a stat handler was hit with a projectile
	OverlappedStatHandler = OtherActor->GetComponentByClass<UStatHandlerComponent>();

	if (!OverlappedStatHandler)
	{
		InitiateDestruction();
		return;
	}
	
	m_TargetHealthComponent = OtherActor->GetComponentByClass<UHealthComponent>();
	m_TargetPoiseComponent = OtherActor->GetComponentByClass<UPoiseComponent>();
	m_CurrentlyOverlappedEnemy = OtherActor;

	if (ProjectileCannotHitEnemyOnOverlap())
	{
		b_CanDealDamageToCurrentEnemy = false;
		return;
	}
	
	b_CanDealDamageToCurrentEnemy = true;
	m_EnemiesHit.Add(m_CurrentlyOverlappedEnemy);
	
	m_CurrentNumberOfActorsOverlapped++;
	m_GameState->GetDelegateData()->GetOnProjectileHitSuccessfulDelegate()->Broadcast(OverlappedStatHandler);
	
	
	if (OtherComp->ComponentHasTag(m_WeakpointTag))
	{
		m_BaseDamage *= m_WeakpointBaseDamageMultiplier;
		m_PoiseDamage *= m_WeakpointPoiseDamageMultiplier;
		b_ProjectileDealtWeakpointDamage = true;
	}

	if (m_TargetPoiseComponent && m_TargetPoiseComponent->IsStunned)
	{
		m_BaseDamage *= m_BaseStunDamageMultiplier;
		b_ProjectileDealtStunnedDamage = true;
	}
}

bool AProjectileBase::ProjectileCannotHitEnemyOnOverlap()
{
	return m_TargetHealthComponent == m_ShooterHealthComponent || m_EnemiesHit.Contains(m_CurrentlyOverlappedEnemy) ||
		m_CurrentNumberOfActorsOverlapped == m_MaxActorsToOverlap;
}

void AProjectileBase::DealDamage()
{
	if (m_TargetHealthComponent)
	{
		m_TargetHealthComponent->Damage(m_BaseDamage, b_ProjectileDealtCriticalDamage,
		b_ProjectileDealtWeakpointDamage, m_Shooter);
	}
	if (m_TargetPoiseComponent) m_TargetPoiseComponent->Damage(m_PoiseDamage);
}

void AProjectileBase::CheckForMaxNumberOfEnemiesOverlapped()
{
	if (m_CurrentNumberOfActorsOverlapped == m_MaxActorsToOverlap)
		InitiateDestruction();
}


