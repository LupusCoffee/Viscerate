// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "StatModifierSystem/StatType.h"
#include "StatModifiableComponentBase.h"
#include "Components/ActorComponent.h"
#include "HealthComponent.generated.h"

UENUM(BlueprintType)
enum EHitType
{
	Anything,
	Melee,
	AnyProj,
	PrimaryProj,
	AlternateProj
};	

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent), Blueprintable)
class GP3_FPS_ROGUELITE_API UHealthComponent : public UStatModifiableComponentBase
{
	GENERATED_BODY()
	UHealthComponent();

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Stats") float DamageCooldown = 1.0f;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Stats") float CurrentDamageCooldownTime = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Stats") float CurrentMaxHealth = 200;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Stats") float CurrentHealth = 0;

	float m_DamageTakenMultiplier = 1;

	bool m_bActorDied = false;
	bool m_bHasReceivedCriticalDamage = false;
	bool m_bHasReceivedWeakpointDamage = false;

protected:
	virtual void BeginPlay() override;

public:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	bool IsActorDead();

	void ResetMultiplier();
	void AddMaxHealth(float PercentageChange, bool UpdateCurrentHealth = false);
	
	//General Methods
	UFUNCTION(BlueprintCallable) void Damage(float HealthValue, bool IsCriticalDamage,
		bool IsWeakPointDamage, AActor* Damager); //Gets called by whatever hits this component
	UFUNCTION(BlueprintCallable) void DamageWithType(float HealthValue, bool IsCriticalDamage,
		bool IsWeakPointDamage, AActor* Damager, EHitType HitType);
	UFUNCTION(BlueprintCallable) void DeathWithType(AActor* Killer, EHitType HitType);
	float GetCurrentHealth();
	float GetMaxHealth();
	float GetHealthPercentage();

	//Blueprint Events
	UFUNCTION(BlueprintImplementableEvent) void OnDamaged(float Value, bool ReceivedCriticalDamage, bool ReceivedWeakpointDamage);
	UFUNCTION(BlueprintImplementableEvent) void OnDeath();
	
	//Overrides
	virtual float Modify(EStats StatToModify, ECalculationType ModificationType, float Value) override;
	virtual float GetValue(EStats StatToGet) override;

	void SetCurrentHealth(float HealthValue);

	void MaximiseHealth();

	bool IsInvulnerable = false;
private:
	float BaseMaxHealth = 200;
};


