// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PlayerCharacter.h"
#include "Components/StatModifiableComponentBase.h"
#include "PlayerCombatComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent), Blueprintable)
class GP3_FPS_ROGUELITE_API UPlayerCombatComponent : public UStatModifiableComponentBase
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UPlayerCombatComponent();
	

protected:
	UPROPERTY() APlayerCharacter* PlayerCharacter;
	UPROPERTY() float MeleeAttackDamage;
	UPROPERTY() float MeleeAttackSpeed;
	UPROPERTY() float MeleeAttackCooldownTime;

	UPROPERTY() float MeleeAttackDamageMultiplierBelow50PercentHP;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;

	//Overrides
	virtual float Modify(EStats StatToModify, ECalculationType ModificationType, float Value) override;
	virtual float GetValue(EStats StatToGet) override;
};
