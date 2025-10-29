#include "Components/EnemyMovementComponent.h"

UEnemyMovementComponent::UEnemyMovementComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UEnemyMovementComponent::BeginPlay()
{
	Super::BeginPlay();
	
}


void UEnemyMovementComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                            FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
}

void UEnemyMovementComponent::RotateToward(AActor* Target)
{
	FVector Direction = Target->GetActorLocation() - GetOwner()->GetActorLocation();
	float Yaw = Direction.ToOrientationRotator().Yaw;
	GetOwner()->SetActorRotation(FRotator
	(
		GetOwner()->GetActorRotation().Pitch,
		Yaw,
		GetOwner()->GetActorRotation().Roll)
	);
}

void UEnemyMovementComponent::MoveForward(float DeltaTime)
{
	GetOwner()->SetActorLocation
	(
		GetOwner()->GetActorLocation()
		+
		GetOwner()->GetActorForwardVector() * MoveSpeed * DeltaTime
	);
}

