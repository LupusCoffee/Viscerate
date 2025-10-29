
#pragma once

#include "CoreMinimal.h"
#include "DelegateData.h"
#include "GameFramework/GameState.h"
#include "RoguelikeGameState.generated.h"

class UGunManagerSubSystem;
class URogueliteGameInstance;

UCLASS()
class GP3_FPS_ROGUELITE_API ARoguelikeGameState : public AGameState
{
	GENERATED_BODY()

public:
	ARoguelikeGameState();
	UFUNCTION(BlueprintCallable)
	UDelegateData* GetDelegateData();

protected:
	UPROPERTY()
	TObjectPtr<UDelegateData> m_DelegateData;
	UPROPERTY()
	TObjectPtr<URogueliteGameInstance> m_GameInstance;
	UPROPERTY()
	TObjectPtr<UGunManagerSubSystem> m_GunManager;

	virtual void BeginPlay() override;
};
