#include "AudioSystem/MusicManager.h"
#include "AkGameplayStatics.h"
#include "RogueliteGameInstance.h"


void UMusicManager::Init(URogueliteGameInstance* GameInstance)
{
	m_GameInstance = GameInstance;
	if (m_GameInstance) m_MusicManagerConfig = GameInstance->MusicManagerConfig;
	if (!m_MusicManagerConfig) return;
	
	//Subscribe to Delegates
	if (!m_GameInstance) return;
	m_GameInstance->GetOnMapStartDelegate()
	->AddDynamic(this, &UMusicManager::StartMusicOnLoadMap);
}

void UMusicManager::Deinit()
{
	//Unsubscribe from delegates
	if (m_GameInstance)
	{
		m_GameInstance->GetOnMapStartDelegate()
		->RemoveDynamic(this, &UMusicManager::StartMusicOnLoadMap);
	}
	
	m_GameInstance = nullptr;
	m_MusicManagerConfig = nullptr;
}

void UMusicManager::StartMusicOnLoadMap(UWorld* LoadedWorld)
{
	if (!m_MusicManagerConfig) return;
	if (!LoadedWorld) return;
	
	if (LoadedWorld->GetName() == m_MusicManagerConfig->MenuMapName)
	{
		if (bMenuMusicPlaying) return;
		PostMusicEventGlobally(m_MusicManagerConfig->StartMenuSwitch);
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, "StartMenuSwitch");
		bMenuMusicPlaying = true;
	}
	else
	{
		if (bGameplayMusicPlaying) return;
		PostMusicEventGlobally(m_MusicManagerConfig->StartGameplaySwitch);
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, "StartGameplaySwitch");
		bGameplayMusicPlaying = true;
	}
}

void UMusicManager::StopMusicOnUnloadMap(FString NextWorld)
{
	if (!m_MusicManagerConfig) return;
	
	if (GetWorld()->GetName() == m_MusicManagerConfig->MenuMapName && NextWorld != m_MusicManagerConfig->MenuMapName)
	{
		//stop menu music
		PostMusicEventGlobally(m_MusicManagerConfig->StopMenuSwitch);
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, "StopMenuSwitch");
		bMenuMusicPlaying = false;
	}
	else if (GetWorld()->GetName() != m_MusicManagerConfig->MenuMapName && NextWorld == m_MusicManagerConfig->MenuMapName)
	{
		//stop gameplay music
		PostMusicEventGlobally(m_MusicManagerConfig->StopGameplaySwitch);
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, "StopGameplaySwitch");
		bGameplayMusicPlaying = false;
	}
}

void UMusicManager::PostMusicEventGlobally(UAkAudioEvent* AkEvent)
{
	if (!AkEvent) return;
	
	UAkGameplayStatics::PostEvent(AkEvent, nullptr, 0,
	FOnAkPostEventCallback(), false);

	GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, "...posted!");
}
