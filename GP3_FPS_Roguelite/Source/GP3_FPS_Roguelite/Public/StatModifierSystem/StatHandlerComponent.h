#pragma once

#include "CoreMinimal.h"
#include "StatType.h"
#include "Components/ActorComponent.h"
#include "StatModifierSystem/Module.h"
#include "StatHandlerComponent.generated.h"

class UStatModifiableComponentBase;
class UStatModifier;


USTRUCT(BlueprintType, Blueprintable)
struct FStatModifierArrayWrapper
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Blueprintable) TArray<UStatModifier*> Array;
	
	FStatModifierArrayWrapper()
	{
		Array = TArray<UStatModifier*>();
	}
};
USTRUCT(BlueprintType, Blueprintable)
struct FStatModifierGroupArrayWrapper
{
	GENERATED_BODY()
	
	FStatModifierGroupArrayWrapper() = default;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Blueprintable) TArray<UStatModifierGroup*> Array;
};


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent), Blueprintable)
class GP3_FPS_ROGUELITE_API UStatHandlerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UStatHandlerComponent();

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Effects")
	TArray<TSubclassOf<UStatModifierGroup>> AvailableEffects;
	UPROPERTY(BlueprintReadWrite)
	TArray<TSubclassOf<UStatModifierGroup>> m_CurrentEffects;
	UPROPERTY(BlueprintReadWrite)
	TMap<TSubclassOf<UStatModifierGroup>, int> m_CurrentEffectsNums;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Stats")
	TArray<TSubclassOf<UModule>> StarterModules;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Stats")
	TArray<TEnumAsByte<EStats>> StatTypeImmunities;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Stats")
	TArray<TAssetSubclassOf<UStatModifier>> StatModifierImmunities;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Stats")
	TArray<TAssetSubclassOf<UStatModifierGroup>> StatModifierGroupImmunities;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="StatsCurrent")
	TMap<TEnumAsByte<EStats>, UStatModifiableComponentBase*> StatModifiableComponents;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="StatsCurrent")
	TMap<TSubclassOf<UStatModifier>, FStatModifierArrayWrapper> TotalStatModifiersMap;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="StatsCurrent")
	TArray<UModule*> AllModules;
	UPROPERTY() TArray<UModule*> TemporarilyRemovedModules;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="StatsCurrent")
	TMap<TSubclassOf<UStatModifier>, int> SingleStatModifiersStackCountMap;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="StatsCurrent")
	TMap<TSubclassOf<UStatModifierGroup>, int> GroupStatModifiersStackCountMap;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="StatsCurrent")
	TMap<TSubclassOf<UStatModifier>, int> IgnoredSingleStatModifiersStackCountMap;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="StatsCurrent")
	TMap<TSubclassOf<UStatModifierGroup>, int> IgnoredGroupStatModifiersStackCountMap;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="StatsCurrent")
	TMap<TEnumAsByte<EStats>, FStatModifierArrayWrapper> OneTimeStatModifiersWithDuration;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="StatsCurrent")
	TMap<TEnumAsByte<EStats>, FStatModifierArrayWrapper> TickingStatModifiersWithDuration;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="StatsCurrent")
	TMap<TEnumAsByte<EStats>, FStatModifierArrayWrapper> TickingStatModifiersWithInfinity;
	
	/*DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FEffectEvent, TArray<UStatModifierGroup*>, CurrentEffects);
	UPROPERTY(BlueprintAssignable) FEffectEvent OnUpdateCurrentEffects;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FEffectNameEvent, FString, EffectName);
	UPROPERTY(BlueprintAssignable) FEffectNameEvent OnEffectAdded;
	UPROPERTY(BlueprintAssignable) FEffectNameEvent OnEffectRemoved;*/
	
	
protected:
	virtual void BeginPlay() override;
	UFUNCTION(BlueprintCallable, Category="StatModifierSystem") void Init();
	UFUNCTION() void ActivateStarterModules();

public:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable) void AddStarterModule(const TSubclassOf<UModule>& Module);
	UFUNCTION(BlueprintCallable) void RemoveStarterModule(const TSubclassOf<UModule>& Module);
	UFUNCTION(BlueprintCallable) void ClearAllStarterModules();
	
	UFUNCTION(BlueprintCallable) void AddModule(UModule* Module);
	UFUNCTION(BlueprintCallable) void RemoveModule(UModule* Module);
	
	UFUNCTION(BlueprintCallable) void TryPushStatModifier(UStatModifier* StatModifierObject); //checks for stacks of single stat modifiers
	UFUNCTION(BlueprintCallable) void TryPushStatModifierGroup(UStatModifierGroup* StatModifierGroup); //checks for stacks of stat modifier groups
	UFUNCTION(BlueprintCallable) void PushStatModifier(UStatModifier* StatModifierObject);
	
	UFUNCTION(BlueprintCallable) void PopStatModifierAsObjectType(UStatModifier* StatModifierObject);
	UFUNCTION(BlueprintCallable) void PopStatModifierAsClass(TSubclassOf<UStatModifier> StatModifierObject);
	UFUNCTION(BlueprintCallable) void PopStatModifierGroupAsObjectType(UStatModifierGroup* StatModifierGroupObject);
	UFUNCTION(BlueprintCallable) void PopStatModifierGroupAsClass(TSubclassOf<UStatModifierGroup> StatModifierGroupClass, bool IndividualModifiers);
	UFUNCTION(BlueprintCallable) bool PopStatModifierOfClass(TSubclassOf<UStatModifier> StatModifierClass);

	//make a "pop all current effects" - take current effects and pop each thing in there
	UFUNCTION(BlueprintCallable) void PopAllCurrentEffects();


	//Synergies / elemental stuff
	UFUNCTION(BlueprintCallable) int GetGroupStack(TSubclassOf<UStatModifierGroup> StatModifierGroupClass);
	UFUNCTION(BlueprintImplementableEvent) void OnElementalDebuffAdded(const FString& Name, TSubclassOf<UStatModifierGroup> Class, int CurrentStackNum);
	UFUNCTION(BlueprintImplementableEvent) void OnElementalDebuffRemoved(const FString& Name, TSubclassOf<UStatModifierGroup> Class, int CurrentStackNum);
	UFUNCTION() void UpdateDebuffs();
	
	
	//Refresh modules upon upgrade
	//note: might fuck with time-based ones, but that doesn't matter when you sit with your inventory anyways
	UFUNCTION() void StartRefreshModules();
	UFUNCTION() void EndRefreshModules();
	
	//TODO: Needs to be refactor asap. Not good.
	/*UFUNCTION() void UpdateCurrentEffect();
	UFUNCTION() bool StatHandlerContainsEffect(TSubclassOf<UStatModifierGroup> Effect);*/
};
