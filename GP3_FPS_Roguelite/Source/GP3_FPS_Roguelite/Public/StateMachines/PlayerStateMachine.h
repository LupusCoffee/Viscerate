#pragma once

#include "CoreMinimal.h"
#include "StateMachineBase.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "UObject/Object.h"
#include "PlayerStateMachine.generated.h"

class APlayerCharacter;

UCLASS()
class GP3_FPS_ROGUELITE_API UPlayerStateMachine : public UStateMachineBase
{
	GENERATED_BODY()

private:
	bool m_bIsIdle;
	bool m_bIsRunning;
	bool m_bIsKicking;
	bool m_bIsJumping;
	bool m_bIsDead;

protected:
	void AddStates() override;
	void InitializeNewState(UClass* StateClass, bool* bPlayerStateMachineBoolToBeUpdated, UCharacterMovementComponent* CharacterMovement);

	UPROPERTY()
	TObjectPtr<APlayerCharacter> m_PlayerOwner;
	
public:
	UPlayerStateMachine(const FObjectInitializer& ObjectInitializer) : UStateMachineBase(ObjectInitializer){}
	virtual void InitStateMachine(AActor* Owner) override;
	UFUNCTION(BlueprintCallable)
	bool GetIsIdle();
	UFUNCTION(BlueprintCallable)
	bool GetIsRunning();
	UFUNCTION(BlueprintCallable)
	bool GetIsJumping();
	UFUNCTION(BlueprintCallable)
	bool GetIsDead();
	UFUNCTION(BlueprintCallable)
	bool GetIsKicking();
	UFUNCTION(BlueprintCallable)
	APlayerCharacter* GetPlayerOwner();

};



