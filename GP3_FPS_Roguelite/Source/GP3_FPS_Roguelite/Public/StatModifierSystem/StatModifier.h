#pragma once

#include "CoreMinimal.h"
#include "MathHelper.h"
#include "StatType.h"
#include "Enums/SFXType.h"
#include "Enums/VFXType.h"
#include "UObject/Object.h"
#include "StatModifier.generated.h"

class UStatModifier;
class UStatModifierGroup;
class UNiagaraSystem;
class UAkAudioEvent;
class UStatModifiableComponentBase;
class IStatModifiableInterface;
class UStatHandlerComponent;


UENUM(BlueprintType)
enum TargetTypeCondition
{
	Ignore		= 0,
	AnyEnemy	= 1,
	MeleeEnemy	= 2,
	RangeEnemy	= 3,
	BruteEnemy	= 4,
	Player		= 5
};

UENUM(BlueprintType)
enum TargetEffectCondition
{
	Ignored		= 0,
	Stunned		= 1
};

USTRUCT(BlueprintType, Blueprintable)
struct FTargetConditions
{
	GENERATED_BODY()
	
	FTargetConditions() = default;

	UPROPERTY(EditDefaultsOnly) bool IgnoreOverHealthPercentageCondition = true;
	UPROPERTY(EditDefaultsOnly, meta=(UIMin = "0.0", UIMax = "1.0")) float TargetOverHealthPercentage = 1;
	UPROPERTY(EditDefaultsOnly) bool IgnoreUnderHealthPercentageCondition = true;
	UPROPERTY(EditDefaultsOnly, meta=(UIMin = "0.0", UIMax = "1.0")) float TargetBelowHealthPercentage = 1;
	UPROPERTY(EditDefaultsOnly) TEnumAsByte<TargetTypeCondition> TargetTypeCondition = TargetTypeCondition::Ignore;
	UPROPERTY(EditDefaultsOnly) TEnumAsByte<TargetEffectCondition> TargetEffectCondition = TargetEffectCondition::Ignored;
	UPROPERTY(EditDefaultsOnly) TArray<TSubclassOf<UStatModifier>> TargetOwnsStatModifiers;
	UPROPERTY(EditDefaultsOnly) TArray<TSubclassOf<UStatModifierGroup>> TargetOwnsStatModifierGroups;
};

USTRUCT(BlueprintType, Blueprintable)
struct FAudioVisuals
{
	GENERATED_BODY()
	
	FAudioVisuals() = default;
	
	UPROPERTY(EditDefaultsOnly)
	TMap<TEnumAsByte<EVFXType>, UNiagaraSystem*> VFXs;

	UPROPERTY(EditDefaultsOnly)
	TMap<TEnumAsByte<ESFXType>, UAkAudioEvent*> SFXs;
};


UCLASS(Blueprintable, EditInlineNew, DefaultToInstanced)
class GP3_FPS_ROGUELITE_API UStatModifier : public UObject
{
	GENERATED_BODY()

	UStatModifier();
	UFUNCTION()	void NotUnrealBeginPlay(UWorld* world);
	
protected:
	//TODO:
	//- add CURRENT AMMO as a stat
	//- add target hp condition: "on enemies below 50% "hp"
	//- add target type condition: "on brute enemies", "on melee enemies", "doesn't matter"
	//- add target effect condition: "on stunned target", "doesn't matter"
	//- add target stat modifier condition: "on burned enemies"
	//- add target stat modifier group condition: "on ignited enemies"

	//Standard Variables
	UPROPERTY(EditDefaultsOnly, Category = "Standard Variables")
	FString StatModifierName;
	UPROPERTY(EditDefaultsOnly, Category = "Standard Variables")
	TEnumAsByte<EStats> StatToModify;
	UPROPERTY(EditDefaultsOnly, Category = "Standard Variables")
	TEnumAsByte<ECalculationType> ModificationType;
	UPROPERTY(EditDefaultsOnly, Category = "Standard Variables")
	float Magnitude = 1;
	UPROPERTY(EditDefaultsOnly, meta = (ToolTip = "If this is true, Duration becomes irrelevant."), Category = "Standard Variables")
	bool bInfiniteDuration = false;
	UPROPERTY(EditDefaultsOnly, meta = (ToolTip = "The duration of the modifciation of the stat."), Category = "Standard Variables")
	float Duration = 0;
	UPROPERTY(EditDefaultsOnly, meta = (ToolTip = "If this is true, Modification Frequency becomes irrelevant."), Category = "Standard Variables")
	bool ModifiesOnce = false;
	UPROPERTY(EditDefaultsOnly, meta = (ToolTip = "How frequencly the magnitude is applied to the stat (in seconds)."), Category = "Standard Variables")
	float ModificationFrequency = 0;
	UPROPERTY(EditDefaultsOnly, meta = (ToolTip = "Upon the stat modifier becoming active, immediately modifies the stat once."), Category = "Standard Variables")
	bool DoImmediateModificationWhenApplied = true;
	UPROPERTY(EditDefaultsOnly, meta = (ToolTip = "When the this Stat Modifier gets removed, the stat it modified goes back to what it was before the modification."), Category = "Standard Variables")
	bool RevertModificationOnRemoval = true;
	UPROPERTY(VisibleAnywhere, meta = (ToolTip = "WIP"), Category = "Standard Variables")
	bool RevertModificationOnEvent = false;
	UPROPERTY(EditDefaultsOnly, Category = "Standard Variables")
	int MaxStacks = 0;
	UPROPERTY() float CurrentDuration;
	UPROPERTY() float CurrentTickInterval;
	UPROPERTY() float AmountModified;

	//Target Conditions
	UPROPERTY(VisibleAnywhere, Category = "Target Conditions")
	FTargetConditions TargetConditions;

	//Visual / Audio Shiz
	UPROPERTY(VisibleAnywhere, Category = "Audio Visuals")
	FAudioVisuals AudioVisuals;
	
	
public:
	UFUNCTION() void Init();
	UFUNCTION() bool TickWithoutApplyingMod(float DeltaTime);
	UFUNCTION() bool TickAndApplyMod(float DeltaTime, UStatModifiableComponentBase* StatModifiableComponent);
	UFUNCTION() void ApplyModification(UStatModifiableComponentBase* StatModifiableComponent);
	UFUNCTION() void RevertModification(UStatModifiableComponentBase* StatModifiableComponent);

	//Setters
	UFUNCTION() void SetMaxStacks(int _MaxStacks);
	
	//Getters
	UFUNCTION() FString GetStatModifierName();
	UFUNCTION() EStats GetStatToModify();
	UFUNCTION() bool IsDurationInfinite();
	UFUNCTION() bool DoesModifyOnce(); //bad naming
	UFUNCTION() bool DoesRevertModification();
	UFUNCTION() int GetMaxStacks();
	UFUNCTION() float GetAmountModified();
	UFUNCTION() float GetCurrentDuration() const;
};
