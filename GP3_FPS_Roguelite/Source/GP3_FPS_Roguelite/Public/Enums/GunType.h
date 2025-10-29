#pragma once

#include "CoreMinimal.h"
#include "GunType.generated.h"

UENUM(BlueprintType)
enum EGunType
{
	Pistol UMETA(DisplayName = "PISTOL"),
	Shotgun UMETA(DisplayName = "SHOTGUN"),
	SubmachineGun UMETA(DisplayName = "SMG"),
};
