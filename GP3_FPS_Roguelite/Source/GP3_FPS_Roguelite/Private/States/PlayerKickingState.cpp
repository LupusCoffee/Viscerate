#include "States/PlayerKickingState.h"

#include "Components/LaunchComponent.h"
#include "Components/PoiseComponent.h"
#include "States/PlayerIdleState.h"

void UPlayerKickingState::InitState(UStateMachineBase* StateMachine, bool* bPlayerStateMachineBoolToBeUpdated,
                                    UCharacterMovementComponent* CharacterMovement)
{
	Super::InitState(StateMachine, bPlayerStateMachineBoolToBeUpdated, CharacterMovement);
	Cast<ARoguelikeGameState>(GetWorld()->GetGameState())->GetDelegateData()->GetOnMeleeLandedDelegate()->AddDynamic(this,
		&UPlayerKickingState::OnMeleeKickLanded);
	Cast<ARoguelikeGameState>(GetWorld()->GetGameState())->GetDelegateData()->GetOnMeleeKickEndedDelegate()->AddDynamic(this,
	&UPlayerKickingState::OnKickingEnded);
}

void UPlayerKickingState::EnterState()
{
	Super::EnterState();
	m_PlayerStateMachineOwner->ToggleCanKick(false);
	m_PlayerStateMachineOwner->GetGameState()->GetDelegateData()->GetOnMeleeKickStartedDelegate()->
	Broadcast(m_PlayerStateMachineOwner->GetMeleeSpeed());
	m_PlayerStateMachineOwner->GetGunSkeletalMeshComponent()->SetVisibility(false, true);
	m_PlayerStateMachineOwner->GetCharacterStaticMeshComponent()->SetVisibility(false, true);
	m_PlayerStateMachineOwner->GetMeleeLegSkeletalMeshComponent()->SetVisibility(true, true);
}

void UPlayerKickingState::UpdateState(float DeltaTime)
{
	Super::UpdateState(DeltaTime);
	m_PlayerStateMachineOwner->MovePlayer();
}

void UPlayerKickingState::ExitState()
{
	Super::ExitState();
}

void UPlayerKickingState::OnKickingEnded()
{
	m_PlayerStateMachineOwner->GetMeleeLegSkeletalMeshComponent()->SetVisibility(false, true);
	m_PlayerStateMachineOwner->GetGunSkeletalMeshComponent()->SetVisibility(true, true);
	m_PlayerStateMachineOwner->GetCharacterStaticMeshComponent()->SetVisibility(true, true);
	m_PlayerStateMachineOwner->ToggleCanKick(true);
	m_PlayerStateMachine->SwitchState(UPlayerIdleState::StaticClass());
}

void UPlayerKickingState::OnMeleeKickLanded()
{
	m_TraceStart = m_PlayerStateMachineOwner->GetMeleeHitStartLocationSceneComponent()->GetComponentLocation();
	m_TraceEnd = m_TraceStart + m_PlayerStateMachineOwner->GetMeleeHitStartLocationSceneComponent()->GetForwardVector()
	* m_PlayerStateMachineOwner->GetMeleeHitBoxCastDistance();
	
	GetWorld()->SweepMultiByChannel(m_HitResults, m_TraceStart, m_TraceEnd, FQuat::Identity, ECC_Pawn,
		FCollisionShape::MakeSphere(m_PlayerStateMachineOwner->GetMeleeHitBoxRadius()), FCollisionQueryParams(), FCollisionResponseParams());

	DrawDebugSphere(GetWorld(), m_TraceStart, m_PlayerStateMachineOwner->GetMeleeHitBoxRadius(),
		10, FColor::Red, false, 0.3f);

	DrawDebugSphere(GetWorld(), m_TraceEnd, m_PlayerStateMachineOwner->GetMeleeHitBoxRadius(),
	10, FColor::Green, false, 0.3f);

	for (int32 i = 0; i < m_HitResults.Num(); i++)
		TryTraceAndDealDamage(m_HitResults[i]);

	m_EnemiesHit.Empty();
}

void UPlayerKickingState::TryTraceAndDealDamage(FHitResult HitResult)
{
	UHealthComponent* OtherActorHealthComponent = nullptr;
	UPoiseComponent* OtherActorPoiseComponent = nullptr;
	ULaunchComponent* OtherActorLaunchComponent = nullptr;

	AActor* OtherActorHit = HitResult.GetActor();

	if (OtherActorHit && m_EnemiesHit.Contains(OtherActorHit))
		return;
	
	if (OtherActorHit)
	{
		OtherActorHealthComponent = OtherActorHit->FindComponentByClass<UHealthComponent>();
		OtherActorPoiseComponent = OtherActorHit->FindComponentByClass<UPoiseComponent>();
		OtherActorLaunchComponent = OtherActorHit->FindComponentByClass<ULaunchComponent>();
	}

	//sorry - mohammed
	if (OtherActorHealthComponent != nullptr && OtherActorPoiseComponent != nullptr)
	{
		m_EnemiesHit.Add(OtherActorHit);
		UStatHandlerComponent* TargetStatHandler = OtherActorHit->GetComponentByClass<UStatHandlerComponent>();
		if (TargetStatHandler) m_PlayerStateMachineOwner->GetGameState()->GetDelegateData()->GetOnMeleeKickHit()->Broadcast(TargetStatHandler);
		
		if (OtherActorPoiseComponent->IsStunned && OtherActorHealthComponent->GetHealthPercentage() < 0.5f)
		{
			OtherActorHealthComponent->DamageWithType(m_PlayerStateMachineOwner->GetMeleeDamage()
				* m_PlayerStateMachineOwner->GetMeleeStunDamageMultiplier()
				* m_PlayerStateMachineOwner->GetMeleeDamageMultiplierBelow50PercentHP(), 
				false, false, m_PlayerStateMachineOwner, EHitType::Melee);
		}
		else if (OtherActorPoiseComponent->IsStunned)
		{
			OtherActorHealthComponent->DamageWithType(m_PlayerStateMachineOwner->GetMeleeDamage()
				* m_PlayerStateMachineOwner->GetMeleeStunDamageMultiplier(),
					false, false, m_PlayerStateMachineOwner, EHitType::Melee);
		}
		else if (OtherActorHealthComponent->GetHealthPercentage() < 0.5f)
		{
			OtherActorHealthComponent->DamageWithType(m_PlayerStateMachineOwner->GetMeleeDamage()
				* m_PlayerStateMachineOwner->GetMeleeDamageMultiplierBelow50PercentHP(),
				false, false, m_PlayerStateMachineOwner, EHitType::Melee);
		}
		else
		{
			OtherActorHealthComponent->DamageWithType(m_PlayerStateMachineOwner->GetMeleeDamage(),
			false, false, m_PlayerStateMachineOwner, EHitType::Melee);
		}
	}

	if (OtherActorLaunchComponent != nullptr)
		OtherActorLaunchComponent->LaunchActor(HitResult.ImpactPoint);
}
