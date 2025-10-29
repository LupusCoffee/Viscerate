#include "Components/ModifiableMovementVariablesComponent.h"


UModifiableMovementVariablesComponent::UModifiableMovementVariablesComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UModifiableMovementVariablesComponent::BeginPlay()
{
	Super::BeginPlay();
	MovementComponent = GetOwner()->GetComponentByClass<UCharacterMovementComponent>();
	PlayerCharacter = Cast<APlayerCharacter>(GetOwner());
}


float UModifiableMovementVariablesComponent::Modify(EStats StatToModify, ECalculationType ModificationType, float Value)
{
	if (!MovementComponent && !PlayerCharacter)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red,
		"WARNING: MovementComponent and PLayerCharacter is Null - cannot modify variables.");
		return -1;
	}
	
	switch (StatToModify)
	{
	case EStats::MoveSpeed:
		if (PlayerCharacter)
		{
			float Speed = Calculate(PlayerCharacter->GetCharacterMovementComponent()->MaxWalkSpeed, Value, ModificationType);
			PlayerCharacter->GetCharacterMovementComponent()->MaxWalkSpeed = Speed;
			return Speed;
		}
		if (MovementComponent) return MovementComponent->MaxWalkSpeed = Calculate(MovementComponent->MaxWalkSpeed, Value, ModificationType);
	}
	return Super::Modify(StatToModify, ModificationType, Value);
}

float UModifiableMovementVariablesComponent::GetValue(EStats StatToGet)
{
	if (!MovementComponent && !PlayerCharacter)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red,
		"WARNING: MovementComponent and PLayerCharacter is Null - cannot modify variables.");
		return -1;
	}
	
	switch (StatToGet)
	{
		case EStats::MoveSpeed:
			if (PlayerCharacter) return PlayerCharacter->GetCurrentMoveSpeed();
			if (MovementComponent) return MovementComponent->MaxWalkSpeed;
	}
	return Super::GetValue(StatToGet);
}

