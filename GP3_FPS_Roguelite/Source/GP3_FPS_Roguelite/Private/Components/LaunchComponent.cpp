#include "Components/LaunchComponent.h"

ULaunchComponent::ULaunchComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}


void ULaunchComponent::BeginPlay()
{
	Super::BeginPlay();
}

void ULaunchComponent::LaunchActor_Implementation(FVector HitPoint)
{
}


void ULaunchComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                     FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

