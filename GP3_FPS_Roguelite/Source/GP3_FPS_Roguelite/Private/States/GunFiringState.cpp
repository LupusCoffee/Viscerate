#include "States/GunFiringState.h"

#include "NiagaraComponent.h"
#include "StateMachines/GunStateMachine.h"
#include "States/GunIdleState.h"
#include "States/GunReloadingState.h"

void UGunFiringState::InitState(UStateMachineBase* StateMachine, UObject* StateMachineOwner,
                                bool* StateMachineBoolToBeUpdated)
{
	Super::InitState(StateMachine, StateMachineOwner, StateMachineBoolToBeUpdated);
	m_GunStateMachine = Cast<UGunStateMachine>(StateMachine);
	m_GunComponent = m_GunStateMachine->GetComponentOwner();
	m_GunSkeletalMesh = m_GunComponent->GetGunSkeletalMeshComponent();

	if (m_GunStateMachine->m_FiringMode == Primary)
		m_GunStateMachine->GetComponentOwner()->GetGameState()->GetDelegateData()->GetOnInitiatePrimaryFireDelegate()
	->AddDynamic(this, &UGunFiringState::FireProjectile);
	else
		m_GunStateMachine->GetComponentOwner()->GetGameState()->GetDelegateData()->GetOnInitiateAlternateFireDelegate()
		->AddDynamic(this, &UGunFiringState::FireProjectile);
}

void UGunFiringState::EnterState()
{
	Super::EnterState();
	m_GunStateMachine->GetComponentOwner()->GetGameState()->GetDelegateData()
	->GetOnGunFireStartedDelegate()->Broadcast(m_GunStateMachine->m_FiringMode,
		m_GunStateMachine->m_ProgressionStats->FireRate/m_GunStateMachine->m_DefaultFireRate,
		m_GunComponent->GetCurrentGunType());
	
	UStatHandlerComponent* OwnerStatHandler = m_GunStateMachine->TryGetOwnerStatHandler();
	if (OwnerStatHandler) m_GunStateMachine->GetComponentOwner()->GetGameState()->
	GetDelegateData()->GetOnFireAnyProjectile()->Broadcast(OwnerStatHandler);
	
	GetWorld()->GetTimerManager().SetTimer(FiringTimerHandle, this, &UGunFiringState::OnFiringEnded,
		60 / m_GunStateMachine->m_ProgressionStats->FireRate, false);
}

void UGunFiringState::ExitState()
{
	Super::ExitState();
	GetWorld()->GetTimerManager().ClearTimer(FiringTimerHandle);
}

void UGunFiringState::OnFiringEnded()
{
	m_GunStateMachine->GetComponentOwner()->GetGameState()->GetDelegateData()
	->GetOnGunFireEndedDelegate()->Broadcast(m_GunStateMachine->m_FiringMode);
	if (m_GunComponent->GunMagIsEmpty())
		m_GunStateMachine->SwitchState(UGunReloadingState::StaticClass());
	else
		m_GunStateMachine->SwitchState(UGunIdleState::StaticClass());
}

void UGunFiringState::FireProjectile()
{
	m_ProjectileSpawnPoint = m_GunSkeletalMesh->GetSocketLocation(FName("FireStartSocket"));

	FVector FiringDirectionVector;

	if (m_GunComponent->m_CurrentHitScanResult.Time == 1.0)
		FiringDirectionVector = m_GunComponent->m_CurrentHitScanResult.TraceEnd - m_ProjectileSpawnPoint;
	else
		FiringDirectionVector = m_GunComponent->m_CurrentHitScanResult.ImpactPoint - m_ProjectileSpawnPoint;

	FiringDirectionVector.Normalize();
	m_ProjectileActor = Cast<APlayerProjectile>(GetWorld()->
		SpawnActor<AActor>(m_GunStateMachine->m_DefaultStats->ProjectileToBeFired, m_ProjectileSpawnPoint, FiringDirectionVector.Rotation()));

	if (m_ProjectileActor == nullptr)
		return;

	m_ProjectileActor->GetComponents<UNiagaraComponent>(m_NiagaraSystemComponentArray);

	UNiagaraSystem* BulletTrailSystem = *m_GunStateMachine->GetComponentOwner()->GetVFXManager()
	->GetCurrentVFXData().Find(m_GunStateMachine->m_BulletTrailVFXEnumType);

	UNiagaraSystem* BulletImpactSystem = *m_GunStateMachine->GetComponentOwner()->GetVFXManager()
	->GetCurrentVFXData().Find(m_GunStateMachine->m_BulletImpactVFXEnumType);

	for (int32 i = 0; i < m_NiagaraSystemComponentArray.Num(); i++)
	{
		if (m_NiagaraSystemComponentArray[i]->ComponentHasTag(m_BulletTrailTagName))
			m_NiagaraSystemComponentArray[i]->SetAsset(BulletTrailSystem);
		else if (m_NiagaraSystemComponentArray[i]->ComponentHasTag(m_BulletImpactTagName))
			m_NiagaraSystemComponentArray[i]->SetAsset(BulletImpactSystem);
	}
	
	m_GunComponent->RemoveBulletsFromMagazine(m_GunStateMachine->m_DefaultStats->AmmoConsumption);

	if (m_ProjectileActor != nullptr)
	{
		m_ProjectileActor->Init(m_GunStateMachine->m_ProgressionStats->Damage,
			m_GunStateMachine->m_ProgressionStats->PoiseDamage,
			m_GunStateMachine->m_DefaultStats->Range,
			m_GunStateMachine->GetComponentOwner()->GetBaseStunDamageMultiplier(),
			m_GunStateMachine->m_DefaultStats->StunDamageMultiplier,
			m_GunStateMachine->m_DefaultStats->CriticalRate,
			m_GunStateMachine->m_DefaultStats->CriticalMultiplier,
			m_GunStateMachine->GetComponentOwner()->GetOwner(),
			m_GunStateMachine->m_FiringMode);
	}

}
