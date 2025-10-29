#include "Projectiles/EnemyProjectile.h"

#include "Components/SphereComponent.h"


AEnemyProjectile::AEnemyProjectile()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AEnemyProjectile::BeginPlay()
{
	Super::BeginPlay();
	SubscribeToBeginOverlapEvent();
}

void AEnemyProjectile::SubscribeToBeginOverlapEvent()
{
	Super::SubscribeToBeginOverlapEvent();
	if (m_CollisionComponent)
		m_CollisionComponent->OnComponentBeginOverlap.AddDynamic(this, &AEnemyProjectile::OnProjectileOverlappedActor);
}

void AEnemyProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AEnemyProjectile::OnProjectileOverlappedActor(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	Super::OnProjectileOverlappedActor(OverlappedComp, OtherActor, OtherComp, OtherBodyIndex, bFromSweep, SweepResult);
	DealDamage();
	CheckForMaxNumberOfEnemiesOverlapped();
}



