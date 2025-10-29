// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SectorType.h"
#include "GameFramework/Actor.h"
#include "StatModifierSystem/Module.h"
#include "Worldgen/EnemyStarterModuleType.h"
#include "Door.generated.h"

enum class ESectorType : uint8;
class UTextRenderComponent;
class UWorld;

UCLASS()
class GP3_FPS_ROGUELITE_API ADoor : public AActor
{
public:
	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;

private:
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ADoor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door Properties")
	ESectorType TargetAddress = ESectorType::Unassigned;

	UPROPERTY(VisibleAnywhere)
	EEnemyStarterModuleType EnemyStarterModuleType = EEnemyStarterModuleType::None;

	void DisplayAddress();
	void DisplayEnemyBuff();
	
	UFUNCTION(BlueprintImplementableEvent)
	void UpdateAddressDisplay(const FString& Text);

	UFUNCTION(BlueprintImplementableEvent)
	void UpdateEnemyBuffDisplay(const FString& Text);

	UFUNCTION(BlueprintImplementableEvent)
	void OnPlayerEnteredDoor();

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	ESectorType GetTargetAddress();

	EEnemyStarterModuleType GetEnemyStarterModuleType() const;

	UFUNCTION(BlueprintCallable)
	bool SetTargetAddress(ESectorType NewAddress);

	void SetEnemyStarterModuleType(EEnemyStarterModuleType EnemyStarterModuleType);
	bool SetTargetAddressAsFightRoom(EEnemyStarterModuleType EnemyStarterModuleType);

	bool TriggerDoorOnce = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door Properties")
	bool SectorCleared = false;
};
