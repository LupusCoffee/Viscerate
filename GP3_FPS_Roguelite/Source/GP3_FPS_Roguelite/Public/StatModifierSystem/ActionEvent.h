#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "ActionEvent.generated.h"

//- create another type of modifier > more like an action effect to a module's condition: "knocks back target", "explodes surrounding target", "target becomes invincible for a time", "chain lightning"
//		> OnReloadingWeapon, reload everything
//		> OnEnemyHit, chain a portion of damage to x surrounding enemies
UCLASS(Blueprintable)
class GP3_FPS_ROGUELITE_API UActionEvent : public UObject
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly) FString ActionEventName;
};
