
#include "Core/RoguelikeGameState.h"
#include "RogueliteGameInstance.h"
#include "Subsystems/GunManagerSubSystem.h"

ARoguelikeGameState::ARoguelikeGameState()
{
	m_DelegateData = CreateDefaultSubobject<UDelegateData>(FName("DelegateData"));
}

UDelegateData* ARoguelikeGameState::GetDelegateData()
{
	return m_DelegateData;
}

void ARoguelikeGameState::BeginPlay()
{
	Super::BeginPlay();
	m_GameInstance = Cast<URogueliteGameInstance>(GetGameInstance());
	
	if (m_GameInstance != nullptr)
	{
		m_GameInstance->UpdateGameInstanceWithNewGameStateReference(this);
		m_GunManager = m_GameInstance->GetSubsystem<UGunManagerSubSystem>();
		if (m_GunManager != nullptr)
			m_GunManager->UpdateGunManagerWithNewGameStateReference(this);
	}
}
