#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "EnemyMovementComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent), Blueprintable)
class GP3_FPS_ROGUELITE_API UEnemyMovementComponent : public UActorComponent
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditAnywhere, Blueprintable, Category="AI") float MoveSpeed = 300.0f;
	
public:
	UEnemyMovementComponent();

protected:
	virtual void BeginPlay() override;

public:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Blueprintable) void RotateToward(AActor* ActorToRotateToward);
	UFUNCTION(BlueprintCallable, Blueprintable) void MoveForward(float DeltaTime);
};
