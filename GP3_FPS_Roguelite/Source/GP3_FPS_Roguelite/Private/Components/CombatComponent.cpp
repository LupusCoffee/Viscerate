#include "Components/CombatComponent.h"

UCombatComponent::UCombatComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UCombatComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UCombatComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                     FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

float UCombatComponent::Modify(EStats StatToModify, ECalculationType ModificationType, float Value)
{
	switch (StatToModify)
	{
	case EStats::Enemy_AttackDamage:
		return Damage = Calculate(Damage, Value, ModificationType);
	case EStats::Enemy_RangedAttackTime:
		return AttackTime = Calculate(AttackTime, Value, ModificationType);
	case EStats::Enemy_MeleeAttackSpeed:
		return AttackSpeed = Calculate(AttackSpeed, Value, ModificationType);
	}
	return Super::Modify(StatToModify, ModificationType, Value);
}

float UCombatComponent::GetValue(EStats StatToGet)
{
	switch (StatToGet)
	{
	case EStats::Enemy_AttackDamage: return Damage;
	case EStats::Enemy_RangedAttackTime: return AttackTime;
	case EStats::Enemy_MeleeAttackSpeed: return AttackSpeed;
	}
	return Super::GetValue(StatToGet);
}


