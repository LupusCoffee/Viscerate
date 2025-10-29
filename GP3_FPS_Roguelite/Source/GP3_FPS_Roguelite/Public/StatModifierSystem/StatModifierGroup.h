#pragma once

#include "CoreMinimal.h"
#include "StatModifier.h"
#include "UObject/Object.h"
#include "StatModifierGroup.generated.h"

UCLASS(Blueprintable, EditInlineNew, DefaultToInstanced)
class GP3_FPS_ROGUELITE_API UStatModifierGroup : public UObject
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Standard Variables") FString GroupName;
	UPROPERTY(EditDefaultsOnly, Category = "Standard Variables") TArray<TSubclassOf<UStatModifier>> StatModifierClasses;
	UPROPERTY(VisibleAnywhere, Category = "Standard Variables") bool UseIndividualModifierMaxStack = false;
	UPROPERTY(VisibleAnywhere, meta = (ToolTip = "NOTE: this will change the stat modifier's max stack to whatever this is on begin play. It will revert when we stop playing."), Category = "Standard Variables")
	int MaxStacks = 0;
	UPROPERTY(VisibleAnywhere, Category = "Target Conditions") bool UseIndividualTargetConditions = true;
	UPROPERTY(VisibleAnywhere, Category = "Target Conditions") FTargetConditions TargetConditions;
	UPROPERTY(VisibleAnywhere, Category = "Audio Visuals") bool UseIndividualAudioVisuals = false;
	UPROPERTY(VisibleAnywhere, Category = "Audio Visuals") FAudioVisuals AudioVisuals;

	UPROPERTY() TArray<UStatModifier*> StatModifierObjects;

public:
	UFUNCTION() TArray<UStatModifier*> CreateStatModifierObjectsFromClasses();

	//Getters
	UFUNCTION(BlueprintCallable) FString GetGroupName();
	UFUNCTION() TArray<TSubclassOf<UStatModifier>> GetStatModifierClasses();
	UFUNCTION() TArray<UStatModifier*> GetStatModifierObjects();
	UFUNCTION() bool UsesIndividualModifierMaxStack();
	UFUNCTION() int GetMaxStacks();
	UFUNCTION() bool UsesIndividualAudioVisuals();
};
