#include "Subsystems/WorldTimeManager.h"
#include "Subsystems/TotalStatsCounter.h"

void UWorldTimeManager::OnWorldBeginPlay(UWorld& InWorld)
{
	Super::OnWorldBeginPlay(InWorld);

	TotalStatsCounter = GetWorld()->GetGameInstance()->GetSubsystem<UTotalStatsCounter>();
	ShouldTick = TotalStatsCounter->GetShouldCountValues();
}

void UWorldTimeManager::Deinitialize()
{
	if (TotalStatsCounter)
	{
		TotalStatsCounter->AddGameTime(CurrentTime);
		TotalStatsCounter = nullptr;
	}

	Super::Deinitialize();
}

void UWorldTimeManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!ShouldTick) return;
	
	CurrentTime += DeltaTime;
}

TStatId UWorldTimeManager::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(UYourWorldSubsystem, STATGROUP_Tickables);
}

bool UWorldTimeManager::IsTickable() const
{
	return true;
}

void UWorldTimeManager::UpdateTime()
{
	TotalStatsCounter->AddGameTime(CurrentTime);
}


void UWorldTimeManager::SetShouldTick(bool Value)
{
	ShouldTick = Value;
}

float UWorldTimeManager::GetCurrentTime()
{
	return CurrentTime;
}
