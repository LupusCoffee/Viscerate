#pragma once

#include "StatType.generated.h"

UENUM(BlueprintType)
enum EStats
{
	None								= 0		 UMETA(DisplayName = "None"),

	
	_GENERAL_ooooooooooooooooooooooooooooooooooooo = 1 UMETA(DisplayName = "-- GENERAL ---------------------------------------"),
	
	MaxHealth							= 2 UMETA(DisplayName = "MaxHealth"),
	CurrentHealth						= 3 UMETA(DisplayName = "CurrentHealth"),
	DamageTakenMultiplier				= 34 UMETA(DisplayName = "DamageTakenMultiplier"),
	MoveSpeed							= 4 UMETA(DisplayName = "MoveSpeed"),

	
	_ENEMY_POISE_oooooooooooooooooooooooooooooooooo = 5 UMETA(DisplayName = "-- ENEMY POISE -----------------------------------"),
	
	Enemy_MaxPoise						= 6 UMETA(DisplayName = "Enemy_MaxPoise"),
	Enemy_CurrentPoise					= 35 UMETA(DisplayName = "Enemy_CurrentPoise"),
	Enemy_PoiseMultiplier				= 7 UMETA(DisplayName = "Enemy_PoiseMultiplier"),
	Enemy_PoiseRecoveryCooldown			= 8 UMETA(DisplayName = "Enemy_PoiseRecoveryCooldown"),			//poise bar won't recover if we make the cooldown super big
	Enemy_StunTime						= 9 UMETA(DisplayName = "Enemy_StunTime"),

	
	_ENEMY_COMBAT_oooooooooooooooooooooooooooooooooo = 10 UMETA(DisplayName = "-- ENEMY COMBAT -----------------------------------"),

	Enemy_AttackDamage					= 27 UMETA(DisplayName = "Enemy_AttackDamage"),
	Enemy_RangedAttackTime				= 11 UMETA(DisplayName = "Enemy_RangedAttackTime"),
	Enemy_MeleeAttackSpeed				= 36 UMETA(DisplayName = "Enemy_MeleeAttackSpeed"),

	
	_PLAYER_GUN_COMBAT_oooooooooooooooooooooooooooooooooo = 12 UMETA(DisplayName = "-- PLAYER GUN COMBAT ---------------------------------"),
	
	PlayerGun_ReloadTime				= 13 UMETA(DisplayName = "PlayerGun_ReloadTime"),
	PlayerGun_MaxAmmo					= 14 UMETA(DisplayName = "PlayerGun_MaxAmmo"),
	PlayerGun_CurrentAmmo				= 31 UMETA(DisplayName = "PlayerGun_CurrentAmmo"),
	PlayerGun_AmmoConsumptionLeft		= 15 UMETA(DisplayName = "PlayerGun_AmmoConsumptionLeft"),
	PlayerGun_AmmoConsumptionRight		= 16 UMETA(DisplayName = "PlayerGun_AmmoConsumptionRight"),

	PlayerGun_DamageLeft				= 17 UMETA(DisplayName = "PlayerGun_DamageLeft"),
	PlayerGun_DamageRight				= 18 UMETA(DisplayName = "PlayerGun_DamageRight"),
	
	PlayerGun_PoiseDamageLeft			= 19 UMETA(DisplayName = "PlayerGun_PoiseDamageLeft"),
	PlayerGun_PoiseDamageRight			= 20 UMETA(DisplayName = "PlayerGun_PoiseDamageRight"),

	PlayerGun_FireRateLeft				= 21 UMETA(DisplayName = "PlayerGun_FireRateLeft"),
	PlayerGun_FireRateRight				= 22 UMETA(DisplayName = "PlayerGun_FireRateRight"),

	PlayerGun_CriticalRateLeft			= 23 UMETA(DisplayName = "PlayerGun_CriticalRateLeft"),
	PlayerGun_CriticalRateRight			= 24 UMETA(DisplayName = "PlayerGun_CriticalRateRight"),
	PlayerGun_CriticalMultiplierLeft	= 25 UMETA(DisplayName = "PlayerGun_CriticalMultiplierLeft"),
	PlayerGun_CriticalMultiplierRight	= 26 UMETA(DisplayName = "PlayerGun_CriticalMultiplierRight"),

	PlayerGun_BaseDamageOnStunnedMultiplier		= 101 UMETA(DisplayName = "PlayerGun_BaseDamageOnStunnedMultiplier"),
	PlayerGun_PrimaryDamageOnStunnedMultiplier	= 102 UMETA(DisplayName = "PlayerGun_PrimaryDamageOnStunnedMultiplier"),
	PlayerGun_AltDamageOnStunnedMultiplier		= 103 UMETA(DisplayName = "PlayerGun_AltDamageOnStunnedMultiplier"),

	
	_PLAYER_MELEE_COMBAT_oooooooooooooooooooooooooooooooooo = 28 UMETA(DisplayName = "-- PLAYER MELEE COMBAT ---------------------------------"),

	PlayerMelee_Damage						= 29 UMETA(DisplayName = "PlayerMelee_Damage"),
	PlayerMelee_Speed						= 30 UMETA(DisplayName = "PlayerMelee_Speed"),
	
	PlayerMelee_DamageMultiplierBelow50PercentHP		= 100 UMETA(DisplayName = "PlayerMelee_DamageBelow50%HP")
};