#include "StatModifierSystem/StatModifierGroup.h"

TArray<UStatModifier*> UStatModifierGroup::CreateStatModifierObjectsFromClasses()
{
	for (auto StatModifierClass : StatModifierClasses)
	{
		UStatModifier* StatModifierObject = NewObject<UStatModifier>(this, StatModifierClass);
		StatModifierObject->Init();
		StatModifierObjects.Add(StatModifierObject);
	}
	return StatModifierObjects;
}

//Getters
FString UStatModifierGroup::GetGroupName()
{
	return GroupName;
}

TArray<TSubclassOf<UStatModifier>> UStatModifierGroup::GetStatModifierClasses()
{
	return StatModifierClasses;
}

TArray<UStatModifier*> UStatModifierGroup::GetStatModifierObjects()
{
	return StatModifierObjects;
}

bool UStatModifierGroup::UsesIndividualModifierMaxStack()
{
	return UseIndividualModifierMaxStack;
}

int UStatModifierGroup::GetMaxStacks()
{
	return MaxStacks;
}

bool UStatModifierGroup::UsesIndividualAudioVisuals()
{
	return UseIndividualAudioVisuals;
}
