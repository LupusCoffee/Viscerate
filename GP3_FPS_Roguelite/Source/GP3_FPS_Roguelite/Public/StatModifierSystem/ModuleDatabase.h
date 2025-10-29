// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Module.h"
#include "Engine/DataAsset.h"
#include "ModuleDatabase.generated.h"

/**
 * 
 */
UCLASS(BlueprintType)
class GP3_FPS_ROGUELITE_API UModuleDatabase : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Modules")
	TArray<TSubclassOf<UModule>> Modules;
};
