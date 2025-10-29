// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "StatModifiableComponentBase.h"
#include "Components/ActorComponent.h"
#include "PoiseComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent), Blueprintable)
class GP3_FPS_ROGUELITE_API UPoiseComponent : public UStatModifiableComponentBase
{
	GENERATED_BODY()

public:
	UPoiseComponent();

public:
	UPROPERTY(VisibleAnywhere, Blueprintable, BlueprintReadWrite, Category="PoiseTime") bool IsStunned = false;
	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PoiseStandard") float MaxPoise = 80;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="PoiseStandard") float CurrentPoise = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PoiseStandard") float PoiseMultiplier = 1;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PoiseTime") float PoiseRecoveryTime = 3;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="PoiseTime") float CurrentPoiseRecoveryTime = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PoiseTime") float PoiseRecoveryCooldown = 2;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="PoiseTime") float CurrentPoiseRecoveryCooldown = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PoiseTime") float StunTime = 3;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="PoiseTime") float CurrentStunTime = 0;
	
protected:
	virtual void BeginPlay() override;

public:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;

	//General Methods
	UFUNCTION(BlueprintCallable) void Damage(float PoiseValue); //Gets called by whatever hits this component
	UFUNCTION() void AddPoise(float Value);

	//Delegates / Broadcasts
	UFUNCTION() void Stun();
	UFUNCTION() void StunFinished();
	UFUNCTION(BlueprintImplementableEvent) void OnStun();
	UFUNCTION(BlueprintImplementableEvent) void OnStunFinished();
	
	//Overrides
	virtual float Modify(EStats StatToModify, ECalculationType ModificationType, float Value) override;
	virtual float GetValue(EStats StatToGet) override;
};
