#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "LaunchComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent), Blueprintable)
class GP3_FPS_ROGUELITE_API ULaunchComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	ULaunchComponent();

protected:
	virtual void BeginPlay() override;

public:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintNativeEvent)
	void LaunchActor(FVector HitPoint);

	void LaunchActor_Implementation(FVector HitPoint);
};
