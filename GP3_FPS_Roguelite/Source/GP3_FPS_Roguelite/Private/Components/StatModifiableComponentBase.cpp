#include "Components/StatModifiableComponentBase.h"

UStatModifiableComponentBase::UStatModifiableComponentBase()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UStatModifiableComponentBase::BeginPlay()
{
	Super::BeginPlay();
}

TArray<TEnumAsByte<EStats>> UStatModifiableComponentBase::GetStats()
{
	return ModifiableStats;
}

float UStatModifiableComponentBase::Modify(EStats StatToModify, ECalculationType ModificationType, float Value)
{
	return -1;
}

float UStatModifiableComponentBase::GetValue(EStats StatToGet)
{
	return -1;
}
