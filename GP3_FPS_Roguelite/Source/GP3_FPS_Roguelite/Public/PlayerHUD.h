#pragma once

#include "CoreMinimal.h"
#include "Components/GunComponent.h"
#include "Components/Image.h"
#include "Core/RoguelikeGameState.h"
#include "GameFramework/HUD.h"
#include "StateMachines/PlayerStateMachine.h"
#include "PlayerHUD.generated.h"

UCLASS()
class GP3_FPS_ROGUELITE_API APlayerHUD : public AHUD
{
	GENERATED_BODY()

public:
	APlayerHUD();
	void InitPlayerHUD(UGunComponent* PlayerGun);

protected:
	UPROPERTY()
	TObjectPtr<UImage> m_CrosshairImage;

	UPROPERTY()
	TObjectPtr<UGunComponent> m_PlayerGun;

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable)
	void InitCrosshairImage(UImage* CrosshairImage);

private:

	bool m_bPlayerIsMoving;

	UPROPERTY()
	TObjectPtr<ARoguelikeGameState> m_GameState;
};