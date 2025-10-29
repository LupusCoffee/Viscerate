#include "AudioSystem/AudioSubsystem.h"
#include "AkAudioDevice.h"
#include "AkGameplayStatics.h"
#include "RogueliteGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "Worldgen/DungeonManager.h"
#include "Worldgen/WaveSystem.h"

class UDungeonManager;

#pragma region Init
void UAudioSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	bHasInitialized = false;

	FWorldDelegates::OnPostWorldInitialization.
	AddUObject(this, &UAudioSubsystem::PostWorldInitializeOnce);
	FWorldDelegates::OnPostWorldInitialization.
	AddUObject(this, &UAudioSubsystem::PostWorldInitializeEverytime);
	FWorldDelegates::OnWorldCleanup.
	AddUObject(this, &UAudioSubsystem::WorldCleanUpEverytime);
}

void UAudioSubsystem::PostWorldInitializeOnce(UWorld* World, const UWorld::InitializationValues InitValues)
{
	if (bHasInitialized) return;
	bHasInitialized = true;
	
	//set initial stuff
	AudioDevice = FAkAudioDevice::Get();
	GameInstance = GetWorld()->GetGameInstance<URogueliteGameInstance>();
	if (GameInstance) DungeonManager = GameInstance->GetSubsystem<UDungeonManager>();

	//Create Managers
	MusicManager = NewObject<UMusicManager>(this);
	MusicManager->Init(GameInstance);

	//Default States - todo: make a function for this + add as data asset
	SetLocationStateBasedOnSector();
	SetState(EGameplayState::PreFirstBattle);

	//Subscribe to events
	if (!GameInstance) return;
	GameInstance->GetOnSectorEnteredDelegate()->
	AddDynamic(this, &UAudioSubsystem::SetLocationStateBasedOnSector);
	UWaveSystem* WaveSystem = GameInstance->GetSubsystem<UWaveSystem>();
	if (!WaveSystem) return;
	WaveSystem->OnEnemiesSpawned.AddDynamic(this, &UAudioSubsystem::UAudioSubsystem::SetGameplayStateBasedOnEnemiesLeft2);
}

void UAudioSubsystem::PostWorldInitializeEverytime(UWorld* World, const UWorld::InitializationValues InitValues)
{
	World->GetTimerManager().SetTimerForNextTick(FTimerDelegate::CreateUObject(this, &UAudioSubsystem::MyBeginPlay));
}
void UAudioSubsystem::MyBeginPlay()
{
	m_GameState = GetWorld()->GetGameState<ARoguelikeGameState>();
	if (!m_GameState) return;

	m_GameState->GetDelegateData()->GetOnTargetKilledDelegate()->
	AddDynamic(this, &UAudioSubsystem::OnTargetKilled);

	/*m_GameState->GetDelegateData()->GetOnPlayerDiedDelegate()->
	AddDynamic(this, &UAudioSubsystem::OnPlayerDeath);*/
}
void UAudioSubsystem::WorldCleanUpEverytime(UWorld* World, bool bSessionEnded, bool bCleanupResources)
{
	if (m_GameState)
	{
		m_GameState->GetDelegateData()->GetOnTargetKilledDelegate()->
		RemoveDynamic(this, &UAudioSubsystem::OnTargetKilled);
		/*m_GameState->GetDelegateData()->GetOnPlayerDiedDelegate()->
		RemoveDynamic(this, &UAudioSubsystem::OnPlayerDeath);*/
	}
	
	m_GameState = nullptr;
}

void UAudioSubsystem::Deinitialize()
{
	//Unsubscirbe to events
	if (GameInstance)
	{
		GameInstance->GetOnSectorEnteredDelegate()->
		RemoveDynamic(this, &UAudioSubsystem::SetLocationStateBasedOnSector);
		GameInstance->GetOnSectorEnteredDelegate()->
		RemoveDynamic(this, &UAudioSubsystem::SetGameplayStateBasedOnEnemiesLeft);
	}
	FWorldDelegates::OnPostWorldInitialization.
	RemoveAll(this);
	FWorldDelegates::OnPostWorldInitialization.
	RemoveAll(this);
	FWorldDelegates::OnWorldCleanup.
	RemoveAll(this);

	//Deinitialize managers
	if (MusicManager) MusicManager->Deinit();
	MusicManager = nullptr;
	
	//Deinitialize the rest
	AudioDevice = nullptr;
	GameInstance = nullptr;
	DungeonManager = nullptr;
	
	Super::Deinitialize();
}
#pragma endregion


#pragma region Events
void UAudioSubsystem::SetLocationStateBasedOnSector()
{
	if (!DungeonManager) return;
	ESectorType SectorType = DungeonManager->GetCurrentSectorType();
	FString StateSetMessage = SetState(SectorType);
	GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, StateSetMessage);
}

void UAudioSubsystem::OnTargetKilled(AActor* KilledTarget, AActor* Killer)
{
	SetGameplayStateBasedOnEnemiesLeft();	
}

void UAudioSubsystem::SetGameplayStateBasedOnEnemiesLeft2(const TArray<AEnemyCharacterBase*>& SpawnedEnemies)
{
	SetGameplayStateBasedOnEnemiesLeft();
}

void UAudioSubsystem::SetGameplayStateBasedOnEnemiesLeft()
{
	TArray<AActor*> Enemies;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AEnemyCharacterBase::StaticClass(), Enemies);

	if (Enemies.Num()-1 > 0)
	{
		SetState(EGameplayState::InBattle);
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, "InBattle");
	}
	else
	{
		SetState(EGameplayState::BetweenBattles);
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, "BetweenBattles");
	}
}

/*void UAudioSubsystem::OnPlayerDeath()
{
	UAkGameplayStatics::PostEvent(GameInstance->MusicManagerConfig->OnDeathEvent, nullptr, 0,
	FOnAkPostEventCallback(), false);
}

void UAudioSubsystem::OnPlayerRevival()
{
	UAkGameplayStatics::PostEvent(GameInstance->MusicManagerConfig->OnRevivalEvent, nullptr, 0,
	FOnAkPostEventCallback(), false);
}*/
#pragma endregion


#pragma region States
FString UAudioSubsystem::SetState(ESectorType State)
{
	const UEnum* EnumPtr = FindObject<UEnum>(ANY_PACKAGE, TEXT("ESectorType"), true);
	if (!EnumPtr) return "Could not set an Overarching State";

	FString StateGroup = "SectorType";
	FString StateValue = EnumPtr->GetNameStringByValue(static_cast<int64>(State));
	const wchar_t* Group = *StateGroup;
	const wchar_t* Value = *StateValue;
	
	AudioDevice->SetState(Group, Value);
	return "Location State Set: " + FString(Value);
}

FString UAudioSubsystem::SetState(EGameplayState State)
{
	const UEnum* EnumPtr = FindObject<UEnum>(ANY_PACKAGE, TEXT("EGameplayState"), true);
	if (!EnumPtr) return "Could not set an Overarching State";

	FString StateGroup = "GameplayStates";
	FString StateValue = EnumPtr->GetNameStringByValue(static_cast<int64>(State));
	const wchar_t* Group = *StateGroup;
	const wchar_t* Value = *StateValue;
	
	AudioDevice->SetState(Group, Value);
	return "Gameplay State Set: " + FString(Value);
}
#pragma endregion


#pragma region Getters
UMusicManager* UAudioSubsystem::GetMusicManager()
{
	return MusicManager;
}
#pragma endregion
