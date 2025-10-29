#include "Subsystems/TotalStatsCounter.h"


class ARoguelikeGameState;

void UTotalStatsCounter::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	FWorldDelegates::OnPostWorldInitialization.
	AddUObject(this, &UTotalStatsCounter::PostWorldInitialize);
	FWorldDelegates::OnWorldCleanup.
	AddUObject(this, &UTotalStatsCounter::OnWorldCleanUpHandle);
}

void UTotalStatsCounter::PostWorldInitialize(UWorld* World, const UWorld::InitializationValues InitValues)
{
	World->GetTimerManager().SetTimerForNextTick(FTimerDelegate::CreateUObject(this, &UTotalStatsCounter::MyBeginPlay));
}

void UTotalStatsCounter::MyBeginPlay()
{
	GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, FString::SanitizeFloat(GameTime));
	
	m_GameState = GetWorld()->GetGameState<ARoguelikeGameState>();
	if (!m_GameState) return;
	
	m_GameState->GetDelegateData()->GetOnTargetKilledDelegate()->
	AddDynamic(this, &UTotalStatsCounter::AddKills);
}

void UTotalStatsCounter::OnWorldCleanUpHandle(UWorld* World, bool bSessionEnded, bool bCleanupResources)
{
	if (m_GameState)
	{
		m_GameState->GetDelegateData()->GetOnTargetKilledDelegate()->
		RemoveDynamic(this, &UTotalStatsCounter::AddKills);
	}
}

void UTotalStatsCounter::Deinitialize()
{
	FWorldDelegates::OnPostWorldInitialization.RemoveAll(this);
	FWorldDelegates::OnWorldCleanup.RemoveAll(this);
	
	Super::Deinitialize();
}


void UTotalStatsCounter::StartCountingValues()
{
	ShouldCountValues = true;
}

void UTotalStatsCounter::StopCountingValues()
{
	ShouldCountValues = false;
}

void UTotalStatsCounter::ResetValues()
{
	ShouldCountValues = false;
	
	SectorsCleared = 0;
	GameTime = 0;
	Kills = -1;
	MeleeKills = 0;
	DamageDealt = 0;
}


void UTotalStatsCounter::AddSectorsCleared()
{
	SectorsCleared++;
}

void UTotalStatsCounter::AddGameTime(float Value)
{
	GameTime += Value;
}

void UTotalStatsCounter::AddKills(AActor* Killer, AActor* Killee)
{
	//todo: check so it isn't the player
	
	Kills++;
}

void UTotalStatsCounter::AddMeleeKills()
{
	MeleeKills++;
}

void UTotalStatsCounter::AddDamageDealt(float Value)
{
	DamageDealt += Value;
}

bool UTotalStatsCounter::GetShouldCountValues()
{
	return ShouldCountValues;
}