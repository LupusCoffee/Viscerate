#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Projectiles/PlayerProjectile.h"
#include "GunData.generated.h"


USTRUCT(BlueprintType)
struct FFiringModeProgressionData
{
	GENERATED_BODY()
	
	UPROPERTY(EditDefaultsOnly, Category = "Damage", BlueprintReadOnly)
	float Damage = 10.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Poise Damage", BlueprintReadOnly)
	float PoiseDamage = 10.0f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Fire Rate(Per Minute)", BlueprintReadOnly)
	float FireRate = 100.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Grid Capacity", BlueprintReadOnly)
	int32 GridCapacity = 5;
};

USTRUCT(BlueprintType)
struct FFiringModeDefaultData
{
	GENERATED_BODY()
	
	UPROPERTY(EditDefaultsOnly, Category = "Projectile Asset", BlueprintReadOnly)
	TSubclassOf<APlayerProjectile> ProjectileToBeFired;

	UPROPERTY(EditDefaultsOnly, Category = "Ammo Consumption", BlueprintReadOnly)
	int32 AmmoConsumption = 5;

	UPROPERTY(EditDefaultsOnly, Category = "Critical", BlueprintReadOnly)
	float CriticalRate = 0.1f;

	UPROPERTY(EditDefaultsOnly, Category = "Critical", BlueprintReadOnly)
	float CriticalMultiplier = 1.5f;

	UPROPERTY(EditDefaultsOnly, Category = "Stun", BlueprintReadOnly)
	float StunDamageMultiplier = 1.5f;

	UPROPERTY(EditDefaultsOnly, Category = "Range", BlueprintReadOnly)
	float Range = 1000.0f;
};

UCLASS(BlueprintType, Blueprintable)
class UGunStatData : public UObject
{
	GENERATED_BODY()

public:
	UGunStatData(const FObjectInitializer& ObjectInitializer){}
	
	UPROPERTY(EditDefaultsOnly, Category = "Gun Type")
	TEnumAsByte<EGunType> m_GunType;
	
	UPROPERTY(EditDefaultsOnly, Category = "Gun Skeletal Mesh")
	TObjectPtr<USkeletalMesh> m_GunSkeletalMesh;
	
	UPROPERTY(EditDefaultsOnly, Category = "Reload Time(In Seconds)", BlueprintReadOnly)
	float m_ReloadTime = 1.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Max Ammo", BlueprintReadOnly)
	int32 m_MaxAmmo = 12;

	UPROPERTY(EditDefaultsOnly, Category = "Stun", BlueprintReadOnly)
	float m_BaseStunDamageMultiplier = 1.5f;

	UPROPERTY(EditDefaultsOnly, Category = "Primary Firing Mode Default Data", BlueprintReadOnly)
	FFiringModeDefaultData m_PrimaryFiringModeDefaultData;

	UPROPERTY(EditDefaultsOnly, Category = "Alternate Firing Mode Default Data", BlueprintReadOnly)
	FFiringModeDefaultData m_AlternateFiringModeDefaultData;
	
	UPROPERTY(EditDefaultsOnly, Category = "Levelling Data For Primary Firing Mode")
	TArray<FFiringModeProgressionData> m_PrimaryFiringModeProgressionLevelArray;

	UPROPERTY(EditDefaultsOnly, Category = "Levelling Data For Alternate Firing Mode")
	TArray<FFiringModeProgressionData> m_AlternateFiringModeProgressionLevelArray;
	
};

UCLASS()
class GP3_FPS_ROGUELITE_API UGunData : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category = "Max Level For Weapon")
	int32 m_WeaponMaxLevel = 10;
	
	UPROPERTY(EditDefaultsOnly, Category = "Weapon Data")
	TArray<TSubclassOf<UGunStatData>> m_WeaponData;
};
