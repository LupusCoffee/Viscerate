#include "StatModifierSystem/StatModifier.h"
#include "Components/StatModifiableComponentBase.h"

UStatModifier::UStatModifier(): StatToModify(), AmountModified(0)
{
	CurrentDuration = Duration;

	if (DoImmediateModificationWhenApplied) CurrentTickInterval = 0;
	else CurrentTickInterval = ModificationFrequency;

	AmountModified = 0;
	
	FWorldDelegates::OnPostWorldCreation.AddUObject(this, &UStatModifier::NotUnrealBeginPlay);
}
void UStatModifier::NotUnrealBeginPlay(UWorld* world)
{
	CurrentDuration = Duration;

	if (DoImmediateModificationWhenApplied) CurrentTickInterval = 0;
	else CurrentTickInterval = ModificationFrequency;

	AmountModified = 0;
}

void UStatModifier::Init()
{
	CurrentDuration = Duration;

	if (DoImmediateModificationWhenApplied) CurrentTickInterval = 0;
	else CurrentTickInterval = ModificationFrequency;

	AmountModified = 0;
}

bool UStatModifier::TickWithoutApplyingMod(float DeltaTime)
{
	CurrentDuration -= DeltaTime;
	if (CurrentDuration <= 0) return true;
	return false;
}

bool UStatModifier::TickAndApplyMod(float DeltaTime, UStatModifiableComponentBase* StatModifiableComponent)
{
	//i think this is slightly bug still? sometimes it'll fuck up between
	//two values very close by (for the value gotten from modification)
	
	CurrentDuration -= DeltaTime;
	CurrentTickInterval -= DeltaTime;
	
	if (CurrentTickInterval <= 0)
	{
		CurrentTickInterval = ModificationFrequency;
		ApplyModification(StatModifiableComponent);
		return false;
	}
	
	if (CurrentDuration <= 0)
		return true;
	return false;
}

void UStatModifier::ApplyModification(UStatModifiableComponentBase* StatModifiableComponent)
{
	if (StatModifiableComponent)
	{
		float PreValue = StatModifiableComponent->GetValue(StatToModify);
		float PostValue = StatModifiableComponent->Modify(StatToModify, ModificationType, Magnitude);
		AmountModified += (PreValue - PostValue);
	}
}

//Reverts the exact amount that was given/removed.
void UStatModifier::RevertModification(UStatModifiableComponentBase* StatModifiableComponent)
{
	if (StatModifiableComponent && RevertModificationOnRemoval)
		StatModifiableComponent->Modify(StatToModify, Addition, AmountModified);
}


//Getters
FString UStatModifier::GetStatModifierName()
{
	return StatModifierName;
}

EStats UStatModifier::GetStatToModify()
{
	return StatToModify;
}

bool UStatModifier::IsDurationInfinite()
{
	return bInfiniteDuration;
}

bool UStatModifier::DoesModifyOnce()
{
	return ModifiesOnce;
}

bool UStatModifier::DoesRevertModification()
{
	return RevertModificationOnRemoval;
}

int UStatModifier::GetMaxStacks()
{
	return MaxStacks;
}

float UStatModifier::GetAmountModified()
{
	return AmountModified;
}

float UStatModifier::GetCurrentDuration() const
{
	return CurrentDuration;
}


//Setters
void UStatModifier::SetMaxStacks(int _MaxStacks)
{
	MaxStacks = _MaxStacks;
}
