#include "Components/PoiseComponent.h"

UPoiseComponent::UPoiseComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	
}


void UPoiseComponent::BeginPlay()
{
	Super::BeginPlay();
	
	CurrentPoiseRecoveryCooldown = PoiseRecoveryCooldown;
}

void UPoiseComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (CurrentPoise < 0) CurrentPoise = 0;
	
	//when poise recovery cooldown is over, recover poise
	if (CurrentPoiseRecoveryCooldown > PoiseRecoveryCooldown)
	{
		float RecoveryTimeMultiplier = MaxPoise/PoiseRecoveryTime;
		if (PoiseRecoveryTime == 0) RecoveryTimeMultiplier = 1000000000000000000000000000.0f;
		if (CurrentPoise > 0) CurrentPoise -= DeltaTime * RecoveryTimeMultiplier;
	}
	else CurrentPoiseRecoveryCooldown += DeltaTime;
	
	if (!IsStunned) return;
	if (CurrentStunTime < StunTime)
		CurrentStunTime += DeltaTime;
	else
	{
		StunFinished();
		CurrentStunTime = 0;
		CurrentPoise = 0;
	}
}


//General Methods
void UPoiseComponent::Damage(float PoiseValue)
{
	AddPoise(PoiseValue);
	CurrentPoiseRecoveryCooldown = 0;
}

void UPoiseComponent::AddPoise(float Value)
{
	if (IsStunned) return;
	
	CurrentPoise += Value * PoiseMultiplier;
	
	if (CurrentPoise >= MaxPoise)
	{
		Stun();
	}
}


//Delegates / Broadcasts
void UPoiseComponent::Stun()
{
	//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, "Stunned!!");

	IsStunned = true;
	OnStun();
}

void UPoiseComponent::StunFinished()
{
	//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, "Stun Finished!!");

	IsStunned = false;
	OnStunFinished();
}


//Overrides
float UPoiseComponent::Modify(EStats StatToModify, ECalculationType ModificationType, float Value)
{
	switch (StatToModify)
	{
		case EStats::Enemy_MaxPoise:
			return MaxPoise = Calculate(MaxPoise, Value, ModificationType);
		case EStats::Enemy_PoiseMultiplier:
			return PoiseMultiplier = Calculate(PoiseMultiplier, Value, ModificationType);
		case EStats::Enemy_PoiseRecoveryCooldown:
			CurrentPoiseRecoveryCooldown = 0;
			return PoiseRecoveryCooldown = Calculate(PoiseRecoveryCooldown, Value, ModificationType);
		case EStats::Enemy_StunTime:
			return StunTime = Calculate(StunTime, Value, ModificationType);
	case EStats::Enemy_CurrentPoise:
			float PrePoise = CurrentPoise;
			CurrentPoise = Calculate(CurrentPoise, Value, ModificationType);
			if (CurrentPoise > PrePoise)
			{
				float PoiseTaken = CurrentPoise - PrePoise;
				PoiseTaken = PoiseTaken * PoiseMultiplier;
				CurrentPoise = PoiseTaken + PrePoise;
			}
			if (CurrentPoise < 0) CurrentPoise = 0;
			if (CurrentPoise >= MaxPoise && !IsStunned) Stun();
			return CurrentPoise;
	}
	return Super::Modify(StatToModify, ModificationType, Value);
}

float UPoiseComponent::GetValue(EStats StatToGet)
{
	switch (StatToGet)
	{
		case EStats::Enemy_MaxPoise: return MaxPoise;
		case EStats::Enemy_CurrentPoise: return CurrentPoise;
		case EStats::Enemy_PoiseMultiplier: return PoiseMultiplier;
		case EStats::Enemy_PoiseRecoveryCooldown: return PoiseRecoveryCooldown;
		case EStats::Enemy_StunTime: return StunTime;
	}
	return Super::GetValue(StatToGet);
}

