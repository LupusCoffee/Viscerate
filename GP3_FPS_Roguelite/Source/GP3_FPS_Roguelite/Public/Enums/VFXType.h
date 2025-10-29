#pragma once

#include "CoreMinimal.h"
#include "VFXType.generated.h"

UENUM(BlueprintType)
enum EVFXType
{
	BodyVFX,
	PrimaryFireBulletTrailVFX,
	AlternateFireBulletTrailVFX,
	PrimaryFireMuzzleFlashVFX,
	AlternateFireMuzzleFlashVFX,
	PrimaryFireBulletImpactVFX,
	AlternateFireBulletImpactVFX,
	DeathVFX
};
