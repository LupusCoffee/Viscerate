// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Module.h"
#include "UObject/Object.h"
#include "ChildCondition.generated.h"

UCLASS(Blueprintable, EditInlineNew, DefaultToInstanced)
class GP3_FPS_ROGUELITE_API UChildCondition : public UObject
{
	GENERATED_BODY()
	
	UPROPERTY(EditDefaultsOnly) TEnumAsByte<EConditionType> Condition;
	UPROPERTY(EditDefaultsOnly, meta=(UIMin = "0.0", UIMax = "1.0")) float ChanceOfConditionBeingMet = 1.0f;
	UPROPERTY(EditDefaultsOnly) TArray<TSubclassOf<UStatModifier>> StatModifiersOnConditionActivation;
	UPROPERTY(EditDefaultsOnly) TArray<TSubclassOf<UStatModifierGroup>> StatModifierGroupsOnConditionActivation;
	UPROPERTY(EditDefaultsOnly) TArray<TSubclassOf<UActionEvent>> ActionEventsOnConditionActivation;
	UPROPERTY(EditDefaultsOnly, meta = (ToolTip = "The duration the child conditions are activated upon this condition activating."))
	float ConditionActivatedDuration = 0;
	UPROPERTY(EditDefaultsOnly) TArray<UChildCondition*> ChildConditionsAvailableForActivationOnParentConditionActivation;
};
