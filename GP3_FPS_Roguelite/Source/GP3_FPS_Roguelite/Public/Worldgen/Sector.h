#pragma once

#include "CoreMinimal.h"
#include "FSectorTable.h"
#include "Engine/DataAsset.h"
#include "SectorType.h"
#include "SectorCategory.h"
#include "Sector.generated.h"

class ADoor;

UCLASS(BlueprintType)
class GP3_FPS_ROGUELITE_API USector : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Sectors")
	TMap<ESectorType, FSectorCategory> SectorMap;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Sectors")
	TArray<FSectorTable> SectorTables;
};
