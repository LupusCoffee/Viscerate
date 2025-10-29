// FSectorTable.h
#pragma once

#include "CoreMinimal.h"
#include "SectorType.h"
#include "Engine/World.h"
#include "FSectorTable.generated.h"

enum class ESectorType : uint8;

USTRUCT(BlueprintType)
struct FSectorTable
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Sector")
	TArray<ESectorType> LegalCategories;
};
