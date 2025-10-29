#include "Components/HealthComponent.h"
#include "MathHelper.h"
#include "Core/RoguelikeGameState.h"
#include "Enemies/EnemyCharacterBase.h"

UHealthComponent::UHealthComponent(): UStatModifiableComponentBase()
{
	PrimaryComponentTick.bCanEverTick = true;
}


void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();
	CurrentHealth = CurrentMaxHealth;
	BaseMaxHealth = CurrentMaxHealth;
	CurrentDamageCooldownTime = DamageCooldown+1;
}

void UHealthComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (CurrentDamageCooldownTime < DamageCooldown) CurrentDamageCooldownTime += DeltaTime;
}

bool UHealthComponent::IsActorDead()
{
	return m_bActorDied;
}

void UHealthComponent::ResetMultiplier()
{
	CurrentMaxHealth = BaseMaxHealth;
	CurrentHealth = BaseMaxHealth;
}

void UHealthComponent::AddMaxHealth(float PercentageChange, bool UpdateCurrentHealth)
{
	CurrentMaxHealth *= ( 1 + PercentageChange * 0.01f);

	if (UpdateCurrentHealth)
	{
		CurrentHealth = CurrentMaxHealth;
	}
}

//General Methods
void UHealthComponent::Damage(float HealthValue, bool IsCriticalDamage, bool IsWeakPointDamage, AActor* Damager)
{
	if (IsInvulnerable) return;
	
	if (CurrentDamageCooldownTime < DamageCooldown) return;
	CurrentDamageCooldownTime = 0;

	m_bHasReceivedCriticalDamage = IsCriticalDamage;
	m_bHasReceivedWeakpointDamage = IsWeakPointDamage;
	
	Modify(EStats::CurrentHealth, Subtraction, HealthValue);

	m_bHasReceivedCriticalDamage = false;
	m_bHasReceivedWeakpointDamage = false;
	
	if (CurrentHealth <= 0) DeathWithType(Damager, EHitType::Anything);
}

//probably not the prettiest solution
void UHealthComponent::DamageWithType(float HealthValue, bool IsCriticalDamage, bool IsWeakPointDamage, AActor* Damager, EHitType HitType)
{
	if (IsInvulnerable) return;
	
	if (CurrentDamageCooldownTime < DamageCooldown) return;
	CurrentDamageCooldownTime = 0;
	
	m_bHasReceivedCriticalDamage = IsCriticalDamage;
	m_bHasReceivedWeakpointDamage = IsWeakPointDamage;
	
	Modify(EStats::CurrentHealth, Subtraction, HealthValue);

	m_bHasReceivedCriticalDamage = false;
	m_bHasReceivedWeakpointDamage = false;
	
	if (CurrentHealth <= 0) DeathWithType(Damager, HitType);
}

void UHealthComponent::DeathWithType(AActor* Killer, EHitType HitType)
{
	ARoguelikeGameState* GameState = GetWorld()->GetGameState<ARoguelikeGameState>();
	
	GameState->GetDelegateData()->GetOnTargetKilledDelegate()->Broadcast(this->GetOwner(), Killer);
	switch (HitType)
	{
		case EHitType::Melee:
			GameState->GetDelegateData()->GetOnTargetKilledWithMeleeDelegate()->Broadcast(this->GetOwner(), Killer);
			break;
	}
	OnDeath();

	m_bActorDied = true;
	AActor* Owner = GetOwner();
	Owner->SetActorHiddenInGame(true);
	Owner->SetActorEnableCollision(false);
}

float UHealthComponent::GetCurrentHealth()
{
	return CurrentHealth;
}

float UHealthComponent::GetMaxHealth()
{
	return CurrentMaxHealth;
}

float UHealthComponent::GetHealthPercentage()
{
	return CurrentHealth / CurrentMaxHealth;
}

void UHealthComponent::SetCurrentHealth(float HealthValue)
{
	if (FMath::IsNearlyZero(HealthValue, 0.1f)) return;

	CurrentHealth = HealthValue;
}

void UHealthComponent::MaximiseHealth()
{
	CurrentHealth = CurrentMaxHealth;
}


//Overrides
float UHealthComponent::Modify(EStats StatToModify, ECalculationType ModificationType, float Value)
{
	switch (StatToModify)
	{
		case EStats::MaxHealth:	return CurrentMaxHealth = Calculate(CurrentMaxHealth, Value, ModificationType);
		case EStats::DamageTakenMultiplier:	return m_DamageTakenMultiplier = Calculate(m_DamageTakenMultiplier, Value, ModificationType);
		case EStats::CurrentHealth:
			float PreHealth = CurrentHealth;
			CurrentHealth = Calculate(CurrentHealth, Value, ModificationType);

			//bruh
			if (CurrentHealth < PreHealth)
			{
				float DamageTaken = PreHealth - CurrentHealth;
				DamageTaken = DamageTaken * m_DamageTakenMultiplier;
				CurrentHealth = PreHealth - DamageTaken;
				OnDamaged(PreHealth-CurrentHealth, m_bHasReceivedCriticalDamage, m_bHasReceivedWeakpointDamage); //this should probably be a different event, and then Damage has its own
				//if (CurrentHealth <= 0) Death(); hmmmmmmmmmmmmm
			}
		
			if (CurrentHealth > CurrentMaxHealth) CurrentHealth = CurrentMaxHealth;
			return CurrentHealth;
	}
	return Super::Modify(StatToModify, ModificationType, Value);
}

float UHealthComponent::GetValue(EStats StatToGet)
{
	switch (StatToGet)
	{
		case EStats::MaxHealth:	return CurrentMaxHealth;
		case EStats::CurrentHealth:	return CurrentHealth;
		case EStats::DamageTakenMultiplier: return m_DamageTakenMultiplier;
	default: return Super::GetValue(StatToGet);
	}
}

