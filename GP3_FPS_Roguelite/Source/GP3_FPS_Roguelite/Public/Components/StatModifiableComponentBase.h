// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include <rapidjson/internal/stack.h>

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "StatModifierSystem/StatType.h"
#include "MathHelper.h"
#include "StatModifiableComponentBase.generated.h"

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class GP3_FPS_ROGUELITE_API UStatModifiableComponentBase : public UActorComponent
{
	GENERATED_BODY()

public:
	UStatModifiableComponentBase();
	virtual void BeginPlay() override;

protected:
	UPROPERTY(EditAnywhere)
	TArray<TEnumAsByte<EStats>> ModifiableStats;

public:
	TArray<TEnumAsByte<EStats>> GetStats();
	
	//Returns new amount.
	virtual float Modify(EStats StatToModify, ECalculationType ModificationType, float Value);
	
	virtual float GetValue(EStats StatToGet);
};
