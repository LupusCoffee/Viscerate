// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ProjectileBase.h"
#include "GameFramework/Actor.h"
#include "StatModifierSystem/StatModifier.h"
#include "EnemyProjectile.generated.h"

UCLASS(BlueprintType, Blueprintable)
class GP3_FPS_ROGUELITE_API AEnemyProjectile : public AProjectileBase
{
	GENERATED_BODY()

public:
	AEnemyProjectile();

protected:
	virtual void BeginPlay() override;
	virtual void SubscribeToBeginOverlapEvent() override;  

	UFUNCTION()
	virtual void OnProjectileOverlappedActor(UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult) override;


public:
	virtual void Tick(float DeltaTime) override;
};
