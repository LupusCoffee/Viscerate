// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "StatModifiableComponentBase.h"
#include "Components/ActorComponent.h"
#include "CombatComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent), Blueprintable)
class GP3_FPS_ROGUELITE_API UCombatComponent : public UStatModifiableComponentBase
{
	GENERATED_BODY()

public:
	//Variables that can be edited by a user and read by a state tree
	UPROPERTY(EditAnywhere, Blueprintable, BlueprintReadOnly, Category="AI") float Damage = 100.0f;
	UPROPERTY(EditAnywhere, Blueprintable, BlueprintReadOnly, Category="AI") float AttackSpeed = 1.0f;
	UPROPERTY(EditAnywhere, Blueprintable, BlueprintReadOnly, Category="AI") float AttackRange = 300.0f;
	UPROPERTY(EditAnywhere, Blueprintable, Category="AI") float AttackRadiusWidthHeight = 300.0f;
	UPROPERTY(EditAnywhere, Blueprintable, Category="AI") float AttackRadiusForwardLength = 200.0f;
	UPROPERTY(EditAnywhere, Blueprintable, BlueprintReadOnly, Category="AI") float AttackStartup = 0.3f;
	UPROPERTY(EditAnywhere, Blueprintable, BlueprintReadOnly, Category="AI") float AttackTime = 0.3f;
	
	
	//Variables that can be edited and read by a state tree
	UPROPERTY(VisibleAnywhere, Blueprintable, BlueprintReadWrite) float CurrentStartupTime;
	UPROPERTY(VisibleAnywhere, Blueprintable, BlueprintReadWrite) float CurrentAttackTime;
	UPROPERTY(VisibleAnywhere, Blueprintable, BlueprintReadWrite) bool IsAttacking = true;
	UPROPERTY(VisibleAnywhere, Blueprintable, BlueprintReadWrite) bool IsStartingUp = true;
	
public:
	// Sets default values for this component's properties
	UCombatComponent();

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
