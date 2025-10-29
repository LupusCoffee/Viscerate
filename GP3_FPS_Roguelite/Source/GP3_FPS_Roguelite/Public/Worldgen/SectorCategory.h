// SectorCategory.h
#pragma once

#include "CoreMinimal.h"
#include "Engine/World.h"
#include "SectorCategory.generated.h"

USTRUCT(BlueprintType)
struct FSectorCategory
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Sector")
	TArray<TSoftObjectPtr<UWorld>> Levels;
};