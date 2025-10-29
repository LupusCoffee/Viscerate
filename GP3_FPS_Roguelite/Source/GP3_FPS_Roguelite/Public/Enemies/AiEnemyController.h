#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "AiEnemyController.generated.h"

UCLASS()
class GP3_FPS_ROGUELITE_API AAiEnemyController : public AAIController
{
	GENERATED_BODY()

public:
	AAiEnemyController();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable) FVector GetTargetLocation();
};
