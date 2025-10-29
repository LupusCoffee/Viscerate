// WaveSystem.cpp
#include "Worldgen/WaveSystem.h"
#include "GameplayTagAssetInterface.h"
#include "GameplayTagContainer.h"
#include "Enemies/EnemyCharacterBase.h"
#include "Engine/TargetPoint.h"
#include "Kismet/GameplayStatics.h"
#include "GameplayTags.h"
#include "NiagaraFunctionLibrary.h"


void UWaveSystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	/*if (GetGameInstance())
	{
		Instance = Cast<URogueliteGameInstance>(GetGameInstance());
	}*/

  	if (URogueliteGameInstance* RGI = Cast<URogueliteGameInstance>(GetGameInstance()))
  	{
		if (!RGI->m_SpawnPortalEffect || !RGI->m_MeleeEnemy || !RGI->m_RangedEnemy)
		{
			UE_LOG(LogTemp, Error, TEXT("UWaveSystem::Initialize. Wave System failed to Initialize properly."));
			return;
		}
  		
  		m_SpawnPortalEffect = RGI->m_SpawnPortalEffect;
  		m_MeleeEnemy = RGI->m_MeleeEnemy;
  		m_RangedEnemy = RGI->m_RangedEnemy;
  	}
}

UWaveSystem::UWaveSystem()
{
	//poops and farts
}

/*void UWaveSystem::SetNewGameInstance()
{
	if (GetGameInstance())
	{
		Instance = Cast<URogueliteGameInstance>(GetGameInstance());
	}
}*/

/*TArray<AEnemyCharacterBase*> UWaveSystem::SpawnEnemies(const int32 Sector, const FEnemyWave& EnemyWave,
	TMap<EWaveEnemyType, FCurrentEnemySpawnScalingData> CurrentEnemySpawnScaling) const*/
void UWaveSystem::SpawnEnemies(const int32 Sector, const FEnemyWave& EnemyWave,
	TMap<EWaveEnemyType, FCurrentEnemySpawnScalingData> CurrentEnemySpawnScaling)
{
	//IsSpawning = true;
	TArray<AEnemyCharacterBase*> AllSpawnedEnemies;
	AllSpawnedEnemies.Empty();
	TMap<TSubclassOf<AEnemyCharacterBase>, int32> NumberOfEnemiesToSpawn;
	//int32 TotalNumberOfEnemiesToSpawn = 0;
	//for (const auto& [EnemyBlueprint, NumberToSpawn] : EnemyWave.EnemyWaveEntries)
	for (const auto& [EnemyType, WaveEntry] : EnemyWave.EnemyWaveEntries)
	{
		if (WaveEntry.NumberToSpawn > 0)
		{
			UE_LOG(LogTemp, Warning, TEXT("NumberToSpawn %d."), WaveEntry.NumberToSpawn);
			//if (EnemyBlueprint)
			//{
			//UClass* EnemyClass = EnemyBlueprint.Get();
			TSubclassOf<AEnemyCharacterBase> EnemyClass = GetEnemyBlueprint(EnemyType);
			
			if (EnemyClass)
			{
				int32 NewNumberToSpawn = WaveEntry.NumberToSpawn;
				//if (Sector >= CurrentEnemySpawnScaling[EnemyBlueprint].SectorThisWasChanged)
				if (Sector >= CurrentEnemySpawnScaling[EnemyType].SectorThisWasChanged)
				{
					NewNumberToSpawn += CurrentEnemySpawnScaling[EnemyType].CurrentTotalAdditionalEnemySpawns +
						(CurrentEnemySpawnScaling[EnemyType].CurrentEnemyIncrease *
						((Sector - CurrentEnemySpawnScaling[EnemyType].SectorThisWasChanged)+1));
				}
				NumberOfEnemiesToSpawn.Add(EnemyClass, NewNumberToSpawn);
				//increment
				TotalNumberOfEnemiesToSpawn += NewNumberToSpawn;
			}
			else
			{
				UE_LOG(LogTemp, Warning, TEXT("Enemy class is invalid in Sector %d."), Sector);
			}
			/*}
			else
			{
				UE_LOG(LogTemp, Warning, TEXT("Nullptr on the current enemy blueprint"));
			}*/
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("0 enemies. Not defined with a different value in the editor."));
		}
	}
	
	if (NumberOfEnemiesToSpawn.Num() > 0)
	{
		TArray<AActor*> AvailableEnemySpawnPoints;
		UGameplayStatics::GetAllActorsWithTag(GetWorld(), FName("EnemySpawnPoint"), AvailableEnemySpawnPoints);
		
		if (AvailableEnemySpawnPoints.Num() > 0)
		{
			UE_LOG(LogTemp, Warning, TEXT("Number of enemies to spawn: %d"), TotalNumberOfEnemiesToSpawn);

			for (const TPair<TSubclassOf<AEnemyCharacterBase>, int32>& Pair : NumberOfEnemiesToSpawn) {
				UE_LOG(LogTemp, Warning, TEXT("Number of enemy type[%s] to spawn: %d"), *Pair.Key->GetName(), Pair.Value);
			}
			
			for(int32 CurrentEnemyIndex = 0; CurrentEnemyIndex < TotalNumberOfEnemiesToSpawn; CurrentEnemyIndex++){
				const int32 SpawnIndex = FMath::RandRange(0, AvailableEnemySpawnPoints.Num() - 1);
			
				AEnemyCharacterBase* SpawnedEnemy = nullptr;
				TArray<TSubclassOf<AEnemyCharacterBase>> ValidChoices;
			
				for (const TPair<TSubclassOf<AEnemyCharacterBase>, int32>& Pair : NumberOfEnemiesToSpawn)
				{
					if (Pair.Value > 0)
					{
						ValidChoices.Add(Pair.Key);
					}
				}

				if (ValidChoices.Num() > 0)
				{
					int32 RandomIndex = FMath::RandRange(0, ValidChoices.Num() - 1);
					//UClass* TypeOfEnemyToSpawn = ValidChoices[RandomIndex];

					UE_LOG(LogTemp, Warning, TEXT("Enemy type[%s] will spawn at EnemySpawnPoint%d."),
						*ValidChoices[RandomIndex]->GetName(), SpawnIndex+1);

					OrderedEnemiesToSpawn.Add(ValidChoices[RandomIndex]);
					OrderedEnemySpawnPoints.Add(AvailableEnemySpawnPoints[SpawnIndex]);

					SpawnPortal(AvailableEnemySpawnPoints[SpawnIndex]);
					
					NumberOfEnemiesToSpawn[ValidChoices[RandomIndex]]--;
					AvailableEnemySpawnPoints.RemoveAt(SpawnIndex);
				}

				if (AvailableEnemySpawnPoints.Num() == 0) { break; }
			}
		}
	}
	//return AllSpawnedEnemies;
}

//TArray<AEnemyCharacterBase*> UWaveSystem::SpawnEnemies(const int32 Sector, const FEnemyWave& EnemyWave) const
void UWaveSystem::SpawnEnemies(const int32 Sector, const FEnemyWave& EnemyWave)
{
	//IsSpawning = true;
	TArray<AEnemyCharacterBase*> AllSpawnedEnemies;
	AllSpawnedEnemies.Empty();
	//this->EnemyWave = EnemyWave;
	TMap<UClass*, int32> NumberOfEnemiesToSpawn;
	//int32 TotalNumberOfEnemiesToSpawn = 0;
	for (const auto& [EnemyType, WaveEntry] : EnemyWave.EnemyWaveEntries)
	{
		if (WaveEntry.NumberToSpawn > 0)
		{
			UE_LOG(LogTemp, Warning, TEXT("NumberToSpawn %d."), WaveEntry.NumberToSpawn);
			//if (EnemyBlueprint)
			//{
			//UClass* EnemyClass = EnemyBlueprint.Get();
			TSubclassOf<AEnemyCharacterBase> EnemyClass = GetEnemyBlueprint(EnemyType);
			if (EnemyClass)
			{
				NumberOfEnemiesToSpawn.Add(EnemyClass, WaveEntry.NumberToSpawn);
				//increment
				TotalNumberOfEnemiesToSpawn += WaveEntry.NumberToSpawn;
			}
			else
			{
				UE_LOG(LogTemp, Warning, TEXT("Enemy class is invalid in Sector %d."), Sector);
			}
			/*}
			else
			{
				UE_LOG(LogTemp, Warning, TEXT("Nullptr on the current enemy blueprint"));
			}*/
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("0 enemies. Not defined with a different value in the editor."));
		}
	}
	
	if (NumberOfEnemiesToSpawn.Num() > 0)
	{
		TArray<AActor*> AvailableEnemySpawnPoints;
		UGameplayStatics::GetAllActorsWithTag(GetWorld(), FName("EnemySpawnPoint"), AvailableEnemySpawnPoints);
		
		if (AvailableEnemySpawnPoints.Num() > 0)
		{
			UE_LOG(LogTemp, Warning, TEXT("Number of enemies to spawn: %d"), TotalNumberOfEnemiesToSpawn);

			for (const TPair<UClass*, int32>& Pair : NumberOfEnemiesToSpawn) {
				UE_LOG(LogTemp, Warning, TEXT("Number of enemy type[%s] to spawn: %d"), *Pair.Key->GetName(), Pair.Value);
			}
			
			for(int32 CurrentEnemyIndex = 0; CurrentEnemyIndex < TotalNumberOfEnemiesToSpawn; CurrentEnemyIndex++){
				const int32 SpawnIndex = FMath::RandRange(0, AvailableEnemySpawnPoints.Num() - 1);
			
				AEnemyCharacterBase* SpawnedEnemy = nullptr;
				TArray<UClass*> ValidChoices;
			
				for (const TPair<UClass*, int32>& Pair : NumberOfEnemiesToSpawn)
				{
					if (Pair.Value > 0)
					{
						ValidChoices.Add(Pair.Key);
					}
				}

				if (ValidChoices.Num() > 0)
				{
					int32 RandomIndex = FMath::RandRange(0, ValidChoices.Num() - 1);

					UE_LOG(LogTemp, Warning, TEXT("Enemy type[%s] will spawn at EnemySpawnPoint%d."),
						*ValidChoices[RandomIndex]->GetName(), SpawnIndex+1);

					OrderedEnemiesToSpawn.Add(ValidChoices[RandomIndex]);
					OrderedEnemySpawnPoints.Add(AvailableEnemySpawnPoints[SpawnIndex]);
					
					SpawnPortal(AvailableEnemySpawnPoints[SpawnIndex]);
					
					/*else
					{
						//needs to be changed
						SpawnedEnemy = GetWorld()->SpawnActor<AEnemyCharacterBase>(
							ValidChoices[RandomIndex],
							AvailableEnemySpawnPoints[SpawnIndex]->GetActorLocation(),
							AvailableEnemySpawnPoints[SpawnIndex]->GetActorRotation()
						);
					}*/
					NumberOfEnemiesToSpawn[ValidChoices[RandomIndex]]--;
					AvailableEnemySpawnPoints.RemoveAt(SpawnIndex);
				}
				
				/*if (SpawnedEnemy) {
					AllSpawnedEnemies.Add(SpawnedEnemy);
					AvailableEnemySpawnPoints.RemoveAt(SpawnIndex);
				} else {
					UE_LOG(LogTemp, Warning, TEXT("Couldn't spawn enemy. No more enemies will be spawning."));
					break;
				}*/

				if (AvailableEnemySpawnPoints.Num() == 0) { break; }
			}
		}
	}
	//return AllSpawnedEnemies;

	//OnEnemiesSpawned.Broadcast(AllSpawnedEnemies);
}

void UWaveSystem::SpawnPortal(AActor* SpawnPoint)
{
	if (m_SpawnPortalEffect && OrderedEnemiesToSpawn.Num() > 0 && OrderedEnemySpawnPoints.Num() > 0) {
		UNiagaraComponent* PortalEffect = UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			GetWorld(),
			m_SpawnPortalEffect,
			SpawnPoint->GetActorLocation(),
			SpawnPoint->GetActorRotation(),
			FVector(1.0f),
			false,
			true
		);

		if (!PortalEffect)
		{
			UE_LOG(LogTemp, Warning, TEXT("Failed to spawn portal effect."));
			return;
		}

		// --------- Schedule enemy spawn after delay ---------
		FTimerHandle SpawnDelayTimerHandle;
		GetWorld()->GetTimerManager().SetTimer(
			SpawnDelayTimerHandle,
			this,
			&UWaveSystem::HandleDelayedSpawn,
			DelayTimeForSpawn,
			false
		);
		
		// --------- Schedule portal effect cleanup ---------
		FTimerHandle DestroyHandle;
		GetWorld()->GetTimerManager().SetTimer(DestroyHandle, FTimerDelegate::CreateLambda([=]()
		{
			if (PortalEffect)
			{
				PortalEffect->DestroyComponent();
			}
		}), DelayTimeForSpawn+DelayTimeForPortal, false);
	}
}

TSubclassOf<AEnemyCharacterBase> UWaveSystem::GetEnemyBlueprint(const EWaveEnemyType EnemyType) const
{
	TSubclassOf<AEnemyCharacterBase> EnemyClass = nullptr;
	switch (EnemyType)
	{
		case EWaveEnemyType::Melee:
		{
			EnemyClass = m_MeleeEnemy;
			break;
		}
		case EWaveEnemyType::Ranged:
		{
			EnemyClass = m_RangedEnemy;
			break;
		}
		default:
		{
			break;
		}
	}
	return EnemyClass;
}

void UWaveSystem::HandleDelayedSpawn()
{
	if (!GetWorld()) return;

	TArray<AEnemyCharacterBase*> AllSpawnedEnemies;
	UE_LOG(LogTemp, Warning, TEXT("HandleDelaySpawn"));
	CurrentNumberOfEnemiesSpawned++;
	if (CurrentNumberOfEnemiesSpawned >= TotalNumberOfEnemiesToSpawn)
	{
		OnAllEnemiesSpawned();
	}
}

void UWaveSystem::OnAllEnemiesSpawned()
{
	if (!GetWorld()) return;

	// Safety check for matching lengths
	if (OrderedEnemiesToSpawn.Num() != OrderedEnemySpawnPoints.Num())
	{
		UE_LOG(LogTemp, Error, TEXT("OrderedEnemiesToSpawn and OrderedEnemySpawnPoints mismatch! Spawning aborted."));
		OrderedEnemiesToSpawn.Empty();
		OrderedEnemySpawnPoints.Empty();
		return;
	}

	TArray<AEnemyCharacterBase*> AllSpawnedEnemies;
	UE_LOG(LogTemp, Warning, TEXT("HandleDelaySpawn"));
	for (int Index = 0; Index < OrderedEnemiesToSpawn.Num(); Index++)
	{
		// Defensive null checks
		if (!OrderedEnemiesToSpawn[Index]) {
			UE_LOG(LogTemp, Error, TEXT("Null enemy class at index %d!"), Index);
			continue;
		}
		if (!OrderedEnemySpawnPoints[Index]) {
			UE_LOG(LogTemp, Error, TEXT("Null spawn point at index %d!"), Index);
			continue;
		}

		AEnemyCharacterBase* SpawnedEnemy = Cast<AEnemyCharacterBase>(GetWorld()->SpawnActor(OrderedEnemiesToSpawn[Index]));
		if (!SpawnedEnemy) {
			UE_LOG(LogTemp, Error, TEXT("Failed to spawn enemy at index %d!"), Index);
			continue;
		}

		// Set location and rotation
		SpawnedEnemy->SetActorLocation(OrderedEnemySpawnPoints[Index]->GetActorLocation());
		SpawnedEnemy->SetActorRotation(OrderedEnemySpawnPoints[Index]->GetActorRotation());

		AllSpawnedEnemies.Add(SpawnedEnemy);
	}
	OrderedEnemiesToSpawn.Empty();
	OrderedEnemySpawnPoints.Empty();
	CurrentNumberOfEnemiesSpawned = 0;
	TotalNumberOfEnemiesToSpawn = 0;
	OnEnemiesSpawned.Broadcast(AllSpawnedEnemies);
}
