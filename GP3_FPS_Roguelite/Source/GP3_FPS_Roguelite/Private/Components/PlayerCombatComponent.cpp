#include "Components/PlayerCombatComponent.h"
#include "Kismet/GameplayStatics.h"


// Sets default values for this component's properties
UPlayerCombatComponent::UPlayerCombatComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UPlayerCombatComponent::BeginPlay()
{
	Super::BeginPlay();

	ACharacter* Character = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
	if (Character) PlayerCharacter = Cast<APlayerCharacter>(Character);
}


// Called every frame
void UPlayerCombatComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                           FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

float UPlayerCombatComponent::Modify(EStats StatToModify, ECalculationType ModificationType, float Value)
{
	if (!PlayerCharacter) return -1;
	
	switch (StatToModify)
	{
		case EStats::PlayerMelee_Damage:
			MeleeAttackDamage = Calculate(PlayerCharacter->GetMeleeDamage(), Value, ModificationType);
			PlayerCharacter->SetMeleeDamage(MeleeAttackDamage);
			return MeleeAttackDamage;
		case EStats::PlayerMelee_Speed:
			MeleeAttackSpeed = Calculate(PlayerCharacter->GetMeleeSpeed(), Value, ModificationType);
			PlayerCharacter->SetMeleeSpeed(MeleeAttackSpeed);
			return MeleeAttackSpeed;
		case EStats::PlayerMelee_DamageMultiplierBelow50PercentHP:
			MeleeAttackDamageMultiplierBelow50PercentHP = Calculate(PlayerCharacter->GetMeleeDamageMultiplierBelow50PercentHP(), Value, ModificationType);
			PlayerCharacter->SetMeleeDamageMultiplierBelow50PercentHP(MeleeAttackDamageMultiplierBelow50PercentHP);
			return MeleeAttackDamageMultiplierBelow50PercentHP;
	}
	return Super::Modify(StatToModify, ModificationType, Value);
}

float UPlayerCombatComponent::GetValue(EStats StatToGet)
{
	if (!PlayerCharacter) return -1;
	
	switch (StatToGet)
	{
		case EStats::PlayerMelee_Damage: return PlayerCharacter->GetMeleeDamage();
		case EStats::PlayerMelee_Speed: return PlayerCharacter->GetMeleeSpeed();
		case EStats::PlayerMelee_DamageMultiplierBelow50PercentHP: return PlayerCharacter->GetMeleeDamageMultiplierBelow50PercentHP();
	}
	return Super::GetValue(StatToGet);
}

