#include "StatModifierSystem/StatHandlerComponent.h"
#include "Components/StatModifiableComponentBase.h"
#include "StatModifierSystem/StatModifier.h"
#include "StatModifierSystem/StatModifierGroup.h"

UStatHandlerComponent::UStatHandlerComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UStatHandlerComponent::BeginPlay()
{
	Super::BeginPlay();
	Init();

	ARoguelikeGameState* RoguelikeGameState = GetWorld()->GetGameState<ARoguelikeGameState>();
	if (RoguelikeGameState)
	{
		RoguelikeGameState->GetDelegateData()->GetOnStartRefreshModules()->
		AddDynamic(this, &UStatHandlerComponent::StartRefreshModules);
		RoguelikeGameState->GetDelegateData()->GetOnEndRefreshModules()->
		AddDynamic(this, &UStatHandlerComponent::EndRefreshModules);
	}
}

void UStatHandlerComponent::Init()
{
	//adds OwnerActorComponent for each of its modifiable stats as keys
	//Ex: Key: MaxHealth, Value: HealthComponent & Key: CurrentHealth, Value: HealthComponent.
	for (auto OwnerActorComponent : GetOwner()->GetComponents())
	{
		UStatModifiableComponentBase* StatModifiableComponent = Cast<UStatModifiableComponentBase>(OwnerActorComponent);
		if (!StatModifiableComponent) continue;

		for (auto Stat : StatModifiableComponent->GetStats())
			StatModifiableComponents.Add(Stat, StatModifiableComponent);
	}

	//Delay 0.1 sec activate starter modules
	FTimerHandle TimerHandle;
	GetWorld()->GetTimerManager().SetTimer(TimerHandle, this, &UStatHandlerComponent::ActivateStarterModules, 0.1f, false);
}

void UStatHandlerComponent::ActivateStarterModules()
{
	for (auto Module : StarterModules)
	{
		if (!Module || !Module.GetDefaultObject()) return;
		Module.GetDefaultObject()->ActivateModule(GetOwner(), GetWorld()->GetGameState<ARoguelikeGameState>());
	}
}

void UStatHandlerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	//Tick OneTime Stat Modifiers, remove if done
	for (auto StatModifierArray : OneTimeStatModifiersWithDuration)
	{
		for (auto StatModifier : StatModifierArray.Value.Array)
		{
			if (StatModifier->TickWithoutApplyingMod(DeltaTime))
				PopStatModifierAsObjectType(StatModifier);
		}
	}
	
	//Tick Ticking Stat Modifiers with a duration, remove if done
	for (auto StatModifierArray : TickingStatModifiersWithDuration)
	{
		for (auto StatModifier : StatModifierArray.Value.Array)
		{
			if (StatModifier->TickAndApplyMod(DeltaTime, StatModifiableComponents[StatModifier->GetStatToModify()]))
				PopStatModifierAsObjectType(StatModifier);
		}
	}
	
	//Tick Ticking StatModifiers with Infinity
	for (auto StatModifierArray : TickingStatModifiersWithInfinity)
	{
		for (auto StatModifier : StatModifierArray.Value.Array)
			StatModifier->TickAndApplyMod(DeltaTime, StatModifiableComponents[StatModifier->GetStatToModify()]);
	}
}

void UStatHandlerComponent::AddStarterModule(const TSubclassOf<UModule>& Module)
{
	StarterModules.Add(Module);
}

void UStatHandlerComponent::RemoveStarterModule(const TSubclassOf<UModule>& Module)
{
	StarterModules.Remove(Module);
}

void UStatHandlerComponent::ClearAllStarterModules()
{
	StarterModules.Empty();
}

//Modules
void UStatHandlerComponent::AddModule(UModule* Module)
{
	AllModules.Add(Module);
}

void UStatHandlerComponent::RemoveModule(UModule* Module)
{
	AllModules.Remove(Module);
}

//Stat Modifiers
void UStatHandlerComponent::TryPushStatModifier(UStatModifier* StatModifierObject)
{
	//null return checks
	if (!StatModifierObject) return;
	if (StatModifierObject->GetStatToModify() == EStats::None) return;

	//immunity return checks
	for (auto Stat : StatTypeImmunities)
		if (StatModifierObject->GetStatToModify() == Stat) return;
	for (auto StatModifier : StatModifierImmunities)
		if (StatModifier->GetDefaultObject() == StatModifierObject) return;

	//maximum-stack-limit-reached return checks
	int CurrentStackCount = SingleStatModifiersStackCountMap.FindOrAdd(StatModifierObject->GetClass(), 0);
	int MaxStackCount = StatModifierObject->GetMaxStacks();
	if(MaxStackCount > 0 && CurrentStackCount >= MaxStackCount)
	{
		IgnoredSingleStatModifiersStackCountMap.FindOrAdd(StatModifierObject->GetClass(), 0);
		IgnoredSingleStatModifiersStackCountMap[StatModifierObject->GetClass()]++;
		return;
	}

	//push stat modifier
	SingleStatModifiersStackCountMap[StatModifierObject->GetClass()]++;
	PushStatModifier(StatModifierObject);
}

void UStatHandlerComponent::TryPushStatModifierGroup(UStatModifierGroup* StatModifierGroupObject)
{
	//null return checks
	if (StatModifierGroupObject == nullptr) return;

	//immunities return checks
	for (auto Stat : StatTypeImmunities)
	{
		for (auto StatModifierObject : StatModifierGroupObject->GetStatModifierObjects())
			if (StatModifierObject->GetStatToModify() == Stat) return;
	}
	for (auto StatModifierGroup : StatModifierGroupImmunities)
		if (StatModifierGroup->GetDefaultObject() == StatModifierGroupObject) return;

	int PreStackGroupNum = GetGroupStack(StatModifierGroupObject->GetClass());

	//TODO: refactor this shit
	//maximum-stack-limit-reached return checks and pushing
	if (StatModifierGroupObject->UsesIndividualModifierMaxStack())
	{
		//Check for Max Stacks and Push as Individual Modifiers
		for (auto StatModifierObject : StatModifierGroupObject->GetStatModifierObjects())
		{
			int CurrentStackCount = SingleStatModifiersStackCountMap.FindOrAdd(StatModifierObject->GetClass(), 0);
			int MaxStackCount = StatModifierObject->GetMaxStacks();
			if(MaxStackCount > 0 && CurrentStackCount >= MaxStackCount)
			{
				IgnoredSingleStatModifiersStackCountMap.FindOrAdd(StatModifierObject->GetClass(), 0);
				IgnoredSingleStatModifiersStackCountMap[StatModifierObject->GetClass()]++;
				continue;
			}
			SingleStatModifiersStackCountMap[StatModifierObject->GetClass()]++;
			PushStatModifier(StatModifierObject);
		}
	}
	else
	{
		//Check for Max Stacks and Push as Modifier Group
		int CurrentStackCount = GroupStatModifiersStackCountMap.FindOrAdd(StatModifierGroupObject->GetClass(), 0);
		int MaxStackCount = StatModifierGroupObject->GetMaxStacks();
		if(MaxStackCount > 0 && CurrentStackCount >= MaxStackCount)
		{
			IgnoredGroupStatModifiersStackCountMap.FindOrAdd(StatModifierGroupObject->GetClass(), 0);
			IgnoredGroupStatModifiersStackCountMap[StatModifierGroupObject->GetClass()]++;
			return;
		}
		GroupStatModifiersStackCountMap[StatModifierGroupObject->GetClass()]++;

		//Push stat modifier group's stat modifiers
		for (auto StatModifierObject : StatModifierGroupObject->GetStatModifierObjects())
			PushStatModifier(StatModifierObject);
	}

	//get group stack, send event
	int GroupStackNum = GetGroupStack(StatModifierGroupObject->GetClass());
	if (GroupStackNum > PreStackGroupNum)
	{
		OnElementalDebuffAdded(StatModifierGroupObject->GetGroupName(), StatModifierGroupObject->GetClass(), GroupStackNum);
		m_CurrentEffects.Add(StatModifierGroupObject->GetClass());
		m_CurrentEffectsNums.FindOrAdd(StatModifierGroupObject->GetClass(), GroupStackNum);
        m_CurrentEffectsNums[StatModifierGroupObject->GetClass()] = GroupStackNum;
	}
}

void UStatHandlerComponent::PushStatModifier(UStatModifier* StatModifierObject)
{
	if (!StatModifiableComponents.Contains(StatModifierObject->GetStatToModify()))
	{
		FString StatName = StaticEnum<EStats>()->GetValueAsString(StatModifierObject->GetStatToModify());
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red,
		FString::Printf(TEXT("WARNING: '%s' cannot be added to StatModifiableComponents Map, "
		"as there is no component marked with the stat as a modifiable variable on this Actor."), *StatName));
		return;
	}
	
	TSubclassOf<UStatModifier> StatModifierClass = StatModifierObject->GetClass();
	EStats StatToModify = StatModifierObject->GetStatToModify();
	
	TotalStatModifiersMap.FindOrAdd(StatModifierClass);
	TotalStatModifiersMap[StatModifierClass].Array.Push(StatModifierObject);
	
	if (StatModifierObject->DoesModifyOnce())
	{
		StatModifierObject->ApplyModification(StatModifiableComponents[StatToModify]);
		if (!StatModifierObject->IsDurationInfinite())
		{
			//reorder after time
			OneTimeStatModifiersWithDuration.FindOrAdd(StatToModify);
			OneTimeStatModifiersWithDuration[StatToModify].Array.Push(StatModifierObject);
			
			//should use a seperate function
			OneTimeStatModifiersWithDuration[StatToModify].Array.Sort([] (const UStatModifier& ModifierA, const UStatModifier& ModifierB)
			{
				return ModifierA.GetCurrentDuration() > ModifierB.GetCurrentDuration();
			});
		}
		return;
	}
	
	if (StatModifierObject->IsDurationInfinite())
	{
		TickingStatModifiersWithInfinity.FindOrAdd(StatToModify);
		TickingStatModifiersWithInfinity[StatToModify].Array.Push(StatModifierObject);
	}
	else
	{
		//reorder after time
		TickingStatModifiersWithDuration.FindOrAdd(StatToModify);
		TickingStatModifiersWithDuration[StatToModify].Array.Push(StatModifierObject);

		//should use a seperate function
		TickingStatModifiersWithDuration[StatToModify].Array.Sort([] (const UStatModifier& ModifierA, const UStatModifier& ModifierB)
		{
			return ModifierA.GetCurrentDuration() > ModifierB.GetCurrentDuration();
		});
	}
}


void UStatHandlerComponent::PopStatModifierAsObjectType(UStatModifier* StatModifierObject)
{
	if (IgnoredSingleStatModifiersStackCountMap.Contains(StatModifierObject->GetClass()) &&
		IgnoredSingleStatModifiersStackCountMap[StatModifierObject->GetClass()] > 0)
	{
		IgnoredSingleStatModifiersStackCountMap[StatModifierObject->GetClass()]--;
		return;
	}
	
	if (PopStatModifierOfClass(StatModifierObject->GetClass())) //question to self: why does this have a bool check while group doesn't?
		SingleStatModifiersStackCountMap[StatModifierObject->GetClass()]--;

	UpdateDebuffs();
}

void UStatHandlerComponent::PopStatModifierAsClass(TSubclassOf<UStatModifier> StatModifierClass)
{
	if (IgnoredSingleStatModifiersStackCountMap.Contains(StatModifierClass) &&
		IgnoredSingleStatModifiersStackCountMap[StatModifierClass] > 0)
	{
		IgnoredSingleStatModifiersStackCountMap[StatModifierClass]--;
		return;
	}
	
	if (PopStatModifierOfClass(StatModifierClass)) //question to self: why does this have a bool check while group doesn't?
		SingleStatModifiersStackCountMap[StatModifierClass]--;

	UpdateDebuffs();
}

void UStatHandlerComponent::PopStatModifierGroupAsObjectType(UStatModifierGroup* StatModifierGroupObject)
{
	if (IgnoredGroupStatModifiersStackCountMap.Contains(StatModifierGroupObject->GetClass()) &&
		IgnoredGroupStatModifiersStackCountMap[StatModifierGroupObject->GetClass()] > 0)
	{
		IgnoredGroupStatModifiersStackCountMap[StatModifierGroupObject->GetClass()]--;
		return;
	}
	
	for (auto StatModifierObject : StatModifierGroupObject->GetStatModifierObjects())
		PopStatModifierOfClass(StatModifierObject->GetClass()); //question to self: why does this not have a bool check while single does?
	if (GroupStatModifiersStackCountMap.Contains(StatModifierGroupObject->GetClass())) 
		GroupStatModifiersStackCountMap[StatModifierGroupObject->GetClass()]--;
}

void UStatHandlerComponent::PopStatModifierGroupAsClass(TSubclassOf<UStatModifierGroup> StatModifierGroupClass, bool IndividualModifiers)
{	
	if (IndividualModifiers)
	{
		for (auto StatModifierClass : StatModifierGroupClass.GetDefaultObject()->GetStatModifierClasses())
			PopStatModifierAsClass(StatModifierClass);
		return;
	}
	
	if (IgnoredGroupStatModifiersStackCountMap.Contains(StatModifierGroupClass) &&
		IgnoredGroupStatModifiersStackCountMap[StatModifierGroupClass] > 0)
	{
		IgnoredGroupStatModifiersStackCountMap[StatModifierGroupClass]--;
		return;
	}
	
	for (auto StatModifierClass : StatModifierGroupClass.GetDefaultObject()->GetStatModifierClasses())
		PopStatModifierOfClass(StatModifierClass); //question to self: why does this not have a bool check while single does?
	if (GroupStatModifiersStackCountMap.Contains(StatModifierGroupClass)) //TODO: investigate why this needs a contain thingy - it should NOT
		GroupStatModifiersStackCountMap[StatModifierGroupClass]--;
}

bool UStatHandlerComponent::PopStatModifierOfClass(TSubclassOf<UStatModifier> StatModifierClass)
{
	//Get StatModifierToRemove + StatToRemove
	if (!TotalStatModifiersMap.Contains(StatModifierClass)) return false;
	if (TotalStatModifiersMap[StatModifierClass].Array.Num() <= 0) return false;
	UStatModifier* StatModifierToRemove = TotalStatModifiersMap[StatModifierClass].Array.Last();
	EStats StatToRemove = StatModifierToRemove->GetStatToModify();

	//Revert Modification and Remove
	StatModifierToRemove->RevertModification(StatModifiableComponents[StatToRemove]);
	TotalStatModifiersMap[StatModifierClass].Array.Pop();
	
	//Remove the modifier from all the ticking and duration maps too (if needed)
	if (StatModifierToRemove->DoesModifyOnce() && !StatModifierToRemove->IsDurationInfinite())
	{
		OneTimeStatModifiersWithDuration[StatToRemove].Array.Pop();
		return true;
	}

	if (StatModifierToRemove->DoesModifyOnce()) return true;
	if (StatModifierToRemove->IsDurationInfinite())
		TickingStatModifiersWithInfinity[StatToRemove].Array.Pop();
	else
		TickingStatModifiersWithDuration[StatToRemove].Array.Pop();
	
	return true;
}

void UStatHandlerComponent::PopAllCurrentEffects()
{
	for (auto Element : m_CurrentEffects)
		PopStatModifierGroupAsClass(Element, true);
}

int UStatHandlerComponent::GetGroupStack(TSubclassOf<UStatModifierGroup> StatModifierGroupClass)
{
	int LowestCount = 999999;
	
	for (auto StatModifierClass : StatModifierGroupClass.GetDefaultObject()->GetStatModifierClasses())
	{
		if (!SingleStatModifiersStackCountMap.Contains(StatModifierClass)) continue;
		
		if (SingleStatModifiersStackCountMap[StatModifierClass] < LowestCount)
			LowestCount = SingleStatModifiersStackCountMap[StatModifierClass];
	}

	if (LowestCount == 999999) return 0;
	return LowestCount;
}

void UStatHandlerComponent::UpdateDebuffs()
{
	for (int i = 0; i < m_CurrentEffects.Num(); i++)
	{
		TSubclassOf<UStatModifierGroup> CurrentEffect = m_CurrentEffects[i];
		int PreviousStack = m_CurrentEffectsNums[CurrentEffect];
		int CurrentStack = GetGroupStack(CurrentEffect);
		if (CurrentStack < PreviousStack)
		{
			OnElementalDebuffRemoved(CurrentEffect.GetDefaultObject()->GetGroupName(), CurrentEffect, CurrentStack);
			m_CurrentEffectsNums[CurrentEffect]--;
			m_CurrentEffects.RemoveAt(i);
		}
	}
}

void UStatHandlerComponent::StartRefreshModules()
{
	//Remove and save modules temporarily
	for (int i = 0; i < AllModules.Num(); i++)
		TemporarilyRemovedModules.Add(AllModules[i]);

	for (auto Module : AllModules)
		Module->DectivateModule();
	
	AllModules.Empty();
}

void UStatHandlerComponent::EndRefreshModules()
{
	ARoguelikeGameState* RoguelikeGameState = GetWorld()->GetGameState<ARoguelikeGameState>();
	if (!RoguelikeGameState) return;
	
	for (int i = 0; i < TemporarilyRemovedModules.Num(); i++)
		TemporarilyRemovedModules[i]->ActivateModule(GetOwner(), RoguelikeGameState);

	TemporarilyRemovedModules.Empty();
}

/*bool UStatHandlerComponent::StatHandlerContainsEffect(TSubclassOf<UStatModifierGroup> Effect)
{
	for (auto EffectStatModifierClass : Effect.GetDefaultObject()->GetStatModifierClasses())
	{
		if (!TotalStatModifiersMap.Contains(EffectStatModifierClass)) return false;
		if (TotalStatModifiersMap[EffectStatModifierClass].Array.Num() <= 0) return false;
	}
	return true;
}

void UStatHandlerComponent::UpdateCurrentEffect() //scuffed bahahahaha
{
	//load up the pre effects before we empty the current effects array
	TArray<UStatModifierGroup*> PreEffects = CurrentEffects;

	//Set the current effects array
	CurrentEffects.Empty();
	for (auto Effect : AvailableEffects)
	{
		if (StatHandlerContainsEffect(Effect))
			CurrentEffects.Add(Effect.GetDefaultObject());
	}
	OnUpdateCurrentEffects.Broadcast(CurrentEffects);

	//check pre effects against current effects - which were removed? which were added? Broadcast it!
	for (auto CurrentEffect : CurrentEffects)
	{
		if (!PreEffects.Contains(CurrentEffect))
			OnEffectAdded.Broadcast(CurrentEffect->GetGroupName());
	}
	for (auto PreEffect : PreEffects)
	{
		if (!CurrentEffects.Contains(PreEffect))
			OnEffectRemoved.Broadcast(PreEffect->GetGroupName());
	}
}

void UStatHandlerComponent::UpdateCurrentEffect() //scuffed bahahahaha
{
	//load up the pre effects before we empty the current effects array
	TArray<TSubclassOf<UStatModifierGroup>> PreEffects = m_CurrentEffects;

	//Set the current effects array
	m_CurrentEffects.Empty();
	for (auto Effect : AvailableEffects)
	{
		if (StatHandlerContainsEffect(Effect))
			m_CurrentEffects.Add(Effect);
	}

	//check pre effects against current effects - which were removed? which were added? Broadcast it!
	for (auto CurrentEffect : m_CurrentEffects)
	{
		if (!PreEffects.Contains(CurrentEffect))
			OnEffectAddedEvent(CurrentEffect);
	}
	for (auto PreEffect : PreEffects)
	{
		if (!m_CurrentEffects.Contains(PreEffect))
			OnEffectRemovedEvent(PreEffect);
	}
}

bool UStatHandlerComponent::StatHandlerContainsEffect(TSubclassOf<UStatModifierGroup> Effect)
{
	for (auto EffectStatModifierClass : Effect.GetDefaultObject()->GetStatModifierClasses())
	{
		if (!TotalStatModifiersMap.Contains(EffectStatModifierClass)) return false;
		if (TotalStatModifiersMap[EffectStatModifierClass].Array.Num() <= 0) return false;
	}
	return true;
}*/
