// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnemyCharacterBase.h"
#include "Components/RangedCombatComponent.h"
#include "RangedEnemyCharacter.generated.h"

UCLASS()
class GP3_FPS_ROGUELITE_API ARangedEnemyCharacter : public AEnemyCharacterBase
{
	GENERATED_BODY()

public:
	//Variables that can only be read
	UPROPERTY(VisibleAnywhere, Blueprintable, BlueprintReadWrite) URangedCombatComponent* RangedCombatComponent;
	
public:
	// Sets default values for this character's properties
	ARangedEnemyCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
};
