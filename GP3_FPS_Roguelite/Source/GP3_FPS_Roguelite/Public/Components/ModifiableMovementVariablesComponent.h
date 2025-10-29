#pragma once

#include "CoreMinimal.h"
#include "PlayerCharacter.h"
#include "StatModifiableComponentBase.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "ModifiableMovementVariablesComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent), Blueprintable)
class GP3_FPS_ROGUELITE_API UModifiableMovementVariablesComponent : public UStatModifiableComponentBase
{
	GENERATED_BODY()

protected:
	UPROPERTY() UCharacterMovementComponent* MovementComponent;
	UPROPERTY() APlayerCharacter* PlayerCharacter;
	
public:
	UModifiableMovementVariablesComponent();

	virtual void BeginPlay() override;

	//Overrides
	virtual float Modify(EStats StatToModify, ECalculationType ModificationType, float Value) override;
	virtual float GetValue(EStats StatToGet) override;
};
