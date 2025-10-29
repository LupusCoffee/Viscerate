#include "PlayerHUD.h"
#include "MainCharacterController.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/PanelWidget.h"

APlayerHUD::APlayerHUD()
{
	PrimaryActorTick.bCanEverTick = true;
	SetActorTickEnabled(false);
}

void APlayerHUD::InitPlayerHUD(UGunComponent* PlayerGun)
{
	m_PlayerGun = PlayerGun;
	SetActorTickEnabled(true);
}

void APlayerHUD::InitCrosshairImage(UImage* CrosshairImage)
{
	m_CrosshairImage = CrosshairImage;
}

void APlayerHUD::BeginPlay()
{
	Super::BeginPlay();
	m_GameState = Cast<ARoguelikeGameState>(GetWorld()->GetGameState());
}