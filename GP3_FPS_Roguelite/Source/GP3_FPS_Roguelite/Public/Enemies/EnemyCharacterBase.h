#pragma once

#include "CoreMinimal.h"
#include "Components/EnemyMovementComponent.h"
#include "Components/HealthComponent.h"
#include "Components/PoiseComponent.h"
#include "GameFramework/Character.h"
#include "EnemyCharacterBase.generated.h"

class UMeleeCombatComponent;

UCLASS()
class GP3_FPS_ROGUELITE_API AEnemyCharacterBase : public ACharacter
{
	GENERATED_BODY()

public:
	//Variables that can be edited and accessed by a State Tree
	UPROPERTY(EditAnywhere, Blueprintable, BlueprintReadWrite, Category="AI") float AgroRange = 500.0f;
	
	//Variables that can only be read
	UPROPERTY(VisibleAnywhere, Blueprintable) AActor* Player = nullptr;
	UPROPERTY(VisibleAnywhere, Blueprintable, BlueprintReadWrite) UEnemyMovementComponent* EnemyMovementComponent;
	UPROPERTY(VisibleAnywhere, Blueprintable, BlueprintReadWrite) UHealthComponent* HealthComponent;
	UPROPERTY(VisibleAnywhere, Blueprintable, BlueprintReadWrite) UPoiseComponent* PoiseComponent;
	UPROPERTY(VisibleAnywhere, Blueprintable, BlueprintReadWrite) UMeleeCombatComponent* CombatComponent;
	
public:
	AEnemyCharacterBase();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;
	virtual void Destroyed() override;
};
