// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WorldTimeManager.generated.h"

class UTotalStatsCounter;

UCLASS()
class GP3_FPS_ROGUELITE_API UWorldTimeManager : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;
	virtual void Deinitialize() override;
	
	virtual void Tick(float DeltaTime) override;
	TStatId GetStatId() const;
	bool IsTickable() const;

	UFUNCTION(BlueprintCallable) void UpdateTime();
	UFUNCTION() void SetShouldTick(bool Value);
	UFUNCTION() float GetCurrentTime();

private:
	UPROPERTY() UTotalStatsCounter* TotalStatsCounter = nullptr;
	
	UPROPERTY() bool ShouldTick = false;
	UPROPERTY() float CurrentTime = 0;
};
