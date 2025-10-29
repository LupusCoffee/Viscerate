// Fill out your copyright notice in the Description page of Project Settings.


#include "Worldgen/SectorManager.h"
#include "Worldgen/WaveSystem.h"
#include "Worldgen/WaveEnemyType.h"
#include "RogueliteGameInstance.h"
#include "Worldgen/DungeonManager.h"
#include "StatModifierSystem/StatHandlerComponent.h"
#include "Utils/EditorUtils.h"

// Sets default values for this component's properties
ASectorManager::ASectorManager()
{
	//Super::SetActorTickEnabled(true);
	/*PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
	/*PrimaryActorTick.TickGroup = TG_PrePhysics;
	Super::SetActorTickEnabled(true);*/

	SectorCleared = false;
}

ASectorManager::~ASectorManager()
{
	UE_LOG(LogTemp, Warning, TEXT("SectorManager DESTROYED"));
}

// Called when the game starts
void ASectorManager::BeginPlay()
{
	Super::BeginPlay();

	/*while (SectorEnemySpawnData.Waves.Num() < 4)
	{
		SectorEnemySpawnData.Waves.Add(FEnemyWave());
	}*/
	URogueliteGameInstance* GameInstance = Cast<URogueliteGameInstance>(GetWorld()->GetGameInstance());
	if (GameInstance)
	{
		UWaveSystem* WaveSystem = GameInstance->GetSubsystem<UWaveSystem>();
		UDungeonManager* DungeonManager = GameInstance->GetSubsystem<UDungeonManager>();
		
		if (WaveSystem && DungeonManager)
		{
			WaveSystem->OnEnemiesSpawned.AddDynamic(this, &ASectorManager::HandleEnemiesSpawned);
			DungeonManager->FindDoors();

			if (DungeonManager->GetCurrentSectorType() == ESectorType::Shop || DungeonManager->GetCurrentSectorType() == ESectorType::Elite)
			{
				DungeonManager->AssignExits();
				return;
			}
			
			if (DungeonManager->CurrentSector > 0) //probably needs to be changed to current Wave or something else...
			{
				Enemies.Empty();
				UE_LOG(LogTemp, Warning, TEXT("Sector %d, Wave 1"), DungeonManager->CurrentSector);
				//Enemies = WaveSystem->SpawnEnemies(DungeonManager->SectorsPassed);
				UEnemyWaveSpawnData* WaveSpawnData = GameInstance->EnemyWaveSpawnData;
				if (WaveSpawnData && WaveSpawnData->EnemyWaveSpawnDataEntries.Num() > 0)
				//if (SectorEnemySpawnData.Waves.Num() > 0)
				{
					//if (WaveSpawnData->EnemyWaveSpawnDataEntries[DungeonManager->CurrentWaveEntryIndex-1].Waves.Num() > 0)
					if (DungeonManager->CurrentWaveEntryIndex < WaveSpawnData->EnemyWaveSpawnDataEntries.Num())
					{
						EnemyWaveSpawnEntry = WaveSpawnData->EnemyWaveSpawnDataEntries[DungeonManager->CurrentWaveEntryIndex-1];
					}
					else
					{
						EnemyWaveSpawnEntry = WaveSpawnData->EnemyWaveSpawnDataEntries.Last();
					}
					
					if (EnemyWaveSpawnEntry.Waves.Num() > 0)
					{
						IsScalable = WaveSpawnData->Scalable;
						if (IsScalable)
						{
							//UEnemySpawnScalingData* SpawnScaleData = DungeonManager->EnemySpawnScalingData;
							UEnemySpawnScalingData* SpawnScaleData = GameInstance->EnemySpawnScalingData;
							
							if (SpawnScaleData)
							{
								//if (DungeonManager->CurrentEnemySpawnScaling.Num() == 0 ||
								//	DungeonManager->CurrentEnemySpawnScaling.Num() < EnemyWaveSpawnData.Waves[0].EnemyWaveEntries.Num())
								if (DungeonManager->CurrentEnemySpawnScaling.Num() == 0 ||
									DungeonManager->CurrentEnemySpawnScaling.Num() < EnemyWaveSpawnEntry.Waves.Num())
								{
									//for (int Index = 0; Index < SectorEnemySpawnData.Waves[0].EnemyWaveEntries.Num(); Index++)
									for (const auto [EnemyType, NumberToSpawn] : EnemyWaveSpawnEntry.Waves[0].EnemyWaveEntries)
									{
										DungeonManager->AddNewCurrentEnemySpawnScaling(EnemyType,
											FCurrentEnemySpawnScalingData{0, 0, 0});
									}
								}
								else if (DungeonManager->CurrentEnemySpawnScaling.Num() > EnemyWaveSpawnEntry.Waves[0].EnemyWaveEntries.Num())
								{
									for (const auto [EnemyBlueprint, NumberToSpawn] : EnemyWaveSpawnEntry.Waves[0].EnemyWaveEntries)
									{
										DungeonManager->RemoveCurrentEnemySpawnScaling(EnemyBlueprint);
									}
								}
								
								for (const FEnemySpawnScalingEntry ScalingEntry : DungeonManager->EnemySpawnScalingEntries)
								{
									//if (ScalingEntry.SectorToChangeInAndOnwards == DungeonManager->CurrentSector)
									if (ScalingEntry.SectorToChangeInAndOnwards == DungeonManager->CurrentWaveEntryIndex)
									{
										DungeonManager->ChangeCurrentEnemySpawnIncrement(ScalingEntry);
									}
								}
								/*Enemies = WaveSystem->SpawnEnemies(DungeonManager->CurrentSector,
									EnemyWaveSpawnEntry.Waves[0], DungeonManager->CurrentEnemySpawnScaling);*/
								WaveSystem->SpawnEnemies(DungeonManager->CurrentSector,
									EnemyWaveSpawnEntry.Waves[0], DungeonManager->CurrentEnemySpawnScaling);
								
								//if (NewEnemies.Num() > 0)
								/*if (Enemies.Num() > 0)
								{
									//DungeonManager->UpdateAdditionalEnemySpawns(SectorEnemySpawnData.Waves[0]);
									DungeonManager->UpdateAdditionalEnemySpawns();

									if (DungeonManager->CurrentSector > 1)
									{
										//Enemies = AddStarterModulesToEnemies(DungeonManager->AllEnemyStarterModuleTypes, NewEnemies);
										Enemies = AddStarterModulesToEnemies(DungeonManager->AllEnemyStarterModuleTypes, Enemies);
									}

									CurrentWaveTotalNumberOfEnemies = Enemies.Num();
								}
								else
								{
									DungeonManager->AssignExits();
								}*/
							}
							else
							{
								UE_LOG(LogTemp, Warning, TEXT("SpawnScaleData is nullptr"));
								DungeonManager->AssignExits();
							}
						}
						else
						{
							//Enemies = WaveSystem->SpawnEnemies(DungeonManager->CurrentSector, EnemyWaveSpawnEntry.Waves[0]);
							WaveSystem->SpawnEnemies(DungeonManager->CurrentSector, EnemyWaveSpawnEntry.Waves[0]);

							//if (NewEnemies.Num() > 0)
							/*if (Enemies.Num() > 0)
							{
								if (DungeonManager->CurrentSector > 1)
								{
									//Enemies = AddStarterModulesToEnemies(DungeonManager->AllEnemyStarterModuleTypes, NewEnemies);
									Enemies = AddStarterModulesToEnemies(DungeonManager->AllEnemyStarterModuleTypes, Enemies);
									UE_LOG(LogTemp, Warning, TEXT("Number of enemies with modules: %d"), Enemies.Num());
								}
								
								CurrentWaveTotalNumberOfEnemies = Enemies.Num();
							}
							else
							{
								DungeonManager->AssignExits();
							}*/
						}
					}
					else
					{
						UE_LOG(LogTemp, Warning, TEXT("EnemyWaveSpawnData has missing data in the current Wave entry."));
						DungeonManager->AssignExits();
					}
				}
				else
				{
					UE_LOG(LogTemp, Warning, TEXT("EnemyWaveSpawnData is nullptr or there are no Wave entries."));
					DungeonManager->AssignExits();
				}
				UE_LOG(LogTemp, Warning, TEXT("Enemies trying to spawn: %d"), Enemies.Num());
			}
		}
		GameInstance->GetOnSectorEnteredDelegate()->Broadcast();
	}
	
	/*URogueliteGameInstance* GameInstance = GetGameInstance<URogueliteGameInstance>();
	if (GameInstance) GameInstance->GetOnSectorEnteredDelegate()->Broadcast();*/
}

int32 ASectorManager::GetNumberOfEnemies() const
{
	return Enemies.Num();
}

int32 ASectorManager::GetNumberOfItems() const
{
	return Items.Num();
}

//int32 ASectorManager::RemoveEnemy(AEnemyCharacterBase* Enemy)
void ASectorManager::RemoveEnemy(AEnemyCharacterBase* Enemy)
{
	if (SectorCleared) return;
	if (Enemy && Enemies.Contains(Enemy))
	{
		Enemies.RemoveSingle(Enemy);
		UE_LOG(LogTemp, Warning, TEXT("Enemies remaining: %d"), Enemies.Num());

		bool AllWavesDone = (EnemyWaveSpawnEntry.CurrentWave >= EnemyWaveSpawnEntry.Waves.Num());

		// Advance wave if not done and kill threshold reached
		if (!AllWavesDone && 
			(CurrentWaveTotalNumberOfEnemies - Enemies.Num() >= EnemyWaveSpawnEntry.Waves[EnemyWaveSpawnEntry.CurrentWave-1].KillThresholdToNextWave ||
			Enemies.Num() == 0))
		{
			EnemyWaveSpawnEntry.CurrentWave++;
			if (EnemyWaveSpawnEntry.CurrentWave <= EnemyWaveSpawnEntry.Waves.Num())
			{
				if (URogueliteGameInstance* Instance = Cast<URogueliteGameInstance>(GetWorld()->GetGameInstance()))
				{
					UWaveSystem* WaveSystem = Instance->GetSubsystem<UWaveSystem>();
					UDungeonManager* DungeonManager = Instance->GetSubsystem<UDungeonManager>();
					if (WaveSystem && DungeonManager)
					{
						UE_LOG(LogTemp, Warning, TEXT("Wave %d"), EnemyWaveSpawnEntry.CurrentWave);
						WaveSystem->SpawnEnemies(DungeonManager->CurrentSector, EnemyWaveSpawnEntry.Waves[EnemyWaveSpawnEntry.CurrentWave-1]);
					}
				}
			}
			else
			{
				UE_LOG(LogTemp, Warning, TEXT("No more Wave entries. Not spawning new enemies."));
			}
		}

		// Always check for sector clear at the end!
		if (IsSectorCleared())
		{
			ClearSector();
		}
	}
}

void ASectorManager::RemoveEnemyAt(const int32 Index)
{
	if (SectorCleared) return;
	if (Enemies.Num() > 0)
	{
		Enemies.RemoveAt(Index);

		bool AllWavesDone = (EnemyWaveSpawnEntry.CurrentWave >= EnemyWaveSpawnEntry.Waves.Num());

		// Advance wave if not done and kill threshold reached
		if (!AllWavesDone &&
			CurrentWaveTotalNumberOfEnemies - Enemies.Num() == EnemyWaveSpawnEntry.Waves[EnemyWaveSpawnEntry.CurrentWave-1].KillThresholdToNextWave)
		{
			EnemyWaveSpawnEntry.CurrentWave++;
			if (EnemyWaveSpawnEntry.CurrentWave <= EnemyWaveSpawnEntry.Waves.Num())
			{
				if (URogueliteGameInstance* Instance = Cast<URogueliteGameInstance>(GetWorld()->GetGameInstance()))
				{
					UWaveSystem* WaveSystem = Instance->GetSubsystem<UWaveSystem>();
					UDungeonManager* DungeonManager = Instance->GetSubsystem<UDungeonManager>();
					if (WaveSystem && DungeonManager)
					{
						UE_LOG(LogTemp, Warning, TEXT("Wave %d"), EnemyWaveSpawnEntry.CurrentWave);
						WaveSystem->SpawnEnemies(DungeonManager->CurrentSector, EnemyWaveSpawnEntry.Waves[EnemyWaveSpawnEntry.CurrentWave-1]);
					}
				}
			}
			else
			{
				UE_LOG(LogTemp, Warning, TEXT("No more Wave entries. Not spawning new enemies."));
			}
		}

		// Always check for sector clear at the end!
		if (IsSectorCleared())
		{
			ClearSector();
		}
	}
}

//int32 ASectorManager::RemoveItem(AItemBase* Item)
void ASectorManager::RemoveItem(AItemBase* Item)
{
	//This probably needs to be changed, because it removes the first occurence of the class
	if (Item && Items.Contains(Item))
	{
		//return Items.RemoveSingle(Item);
		Items.RemoveSingle(Item);

		if (Items.Num() == 0)
		{
			
		}
	}
	//return -1;
}

void ASectorManager::RemoveItemAt(const int32 Index)
{
	if (Items.Num() > 0)
	{
		Items.RemoveAt(Index);

		if (Items.Num() == 0)
		{
			
		}
	}
}

/*
void ASectorManager::SpawnNewEnemies()
{
	if (URogueliteGameInstance* Instance = Cast<URogueliteGameInstance>(GetWorld()->GetGameInstance()))
	{
		UWaveSystem* WaveSystem = Instance->GetSubsystem<UWaveSystem>();
		UDungeonManager* DungeonManager = Instance->GetSubsystem<UDungeonManager>();
				
		if (WaveSystem && DungeonManager)
		{
			EnemyWaveSpawnEntry.CurrentWave++;
			UE_LOG(LogTemp, Warning, TEXT("Wave %d"), EnemyWaveSpawnEntry.CurrentWave);
			TArray<AEnemyCharacterBase*> NewEnemies;
			if (EnemyWaveSpawnEntry.CurrentWave <= EnemyWaveSpawnEntry.Waves.Num())
			{
				NewEnemies = WaveSystem->SpawnEnemies(DungeonManager->CurrentSector,
					EnemyWaveSpawnEntry.Waves[EnemyWaveSpawnEntry.CurrentWave-1]);
						
				if (NewEnemies.Num() > 0)
				{
					if (DungeonManager->CurrentSector > 1)
					{
						UE_LOG(LogTemp, Warning, TEXT("Trying to add starter modules to new enemies."));
						//AddStarterModulesToEnemies(DungeonManager->AllEnemyStarterModuleTypes, CurrentWaveTotalNumberOfEnemies);
						//AddStarterModulesToEnemies(DungeonManager->AllEnemyStarterModuleTypes, Enemies.Num()-NewEnemies.Num());
						NewEnemies = AddStarterModulesToEnemies(DungeonManager->AllEnemyStarterModuleTypes, NewEnemies);
					}
					Enemies.Append(NewEnemies);
					CurrentWaveTotalNumberOfEnemies = Enemies.Num();
				}
			}
			else
			{
				UE_LOG(LogTemp, Warning, TEXT("No more entries."));
			}
			UE_LOG(LogTemp, Warning, TEXT("Enemies trying to spawn: %d"), NewEnemies.Num());
		}
	}
}*/

TArray<AEnemyCharacterBase*> ASectorManager::AddStarterModulesToEnemies(const TMap<EEnemyStarterModuleType, int32>& AllEnemyStarterModuleTypes,
	const TArray<AEnemyCharacterBase*>& EnemiesToAddModules)
{
	TArray<AEnemyCharacterBase*> EnemiesWithAddedModules;

	for (int EnemyIndex = 0; EnemyIndex < EnemiesToAddModules.Num(); EnemyIndex++)
	{
		AEnemyCharacterBase* EnemyWithModule = EnemiesToAddModules[EnemyIndex];
		for (const TPair<EEnemyStarterModuleType, int32>& EnemyStarterModule : AllEnemyStarterModuleTypes)
		{
			for (int ModuleIndex = 0; ModuleIndex < EnemyStarterModule.Value; ModuleIndex++)
			{
				if (ModuleIndex == 0 && EnemyStarterModule.Value > 0)
				{
					UE_LOG(LogTemp, Warning, TEXT("Enemy %d, Adding Module: %s, %d times"), EnemyIndex+1,
						*StaticEnum<EEnemyStarterModuleType>()->GetNameStringByValue(static_cast<int64>(EnemyStarterModule.Key)),
						EnemyStarterModule.Value);
				}
				EnemyWithModule->GetComponentByClass<UStatHandlerComponent>()->AddStarterModule(GetModuleBlueprint(EnemyStarterModule.Key));
			}
		}
		EnemiesWithAddedModules.Add(EnemyWithModule);
	}
	UE_LOG(LogTemp, Warning, TEXT("Number of enemies with starter modules: %d"), EnemiesWithAddedModules.Num());
	
	return EnemiesWithAddedModules;
}


UClass* ASectorManager::GetModuleBlueprint(const EEnemyStarterModuleType EnemyStarterModuleType)
{
	UClass* ModuleBPClass = nullptr;
	switch (EnemyStarterModuleType)
	{
		case EEnemyStarterModuleType::HP:
		{
			ModuleBPClass = StaticLoadClass(UModule::StaticClass(),nullptr,
				TEXT("/Game/Blueprints/StatModifierSystem/Modules/EnemyModules/MBP_Enemy_HealthUp.MBP_Enemy_HealthUp_C"));
			break;
		}
		case EEnemyStarterModuleType::Poise_Bar:
		{
			ModuleBPClass = StaticLoadClass(UModule::StaticClass(),nullptr,
				TEXT("/Game/Blueprints/StatModifierSystem/Modules/EnemyModules/MBP_Enemy_PoiseBarUp.MBP_Enemy_PoiseBarUp_C"));
			break;
		}
		case EEnemyStarterModuleType::Atk_Speed:
		{
			ModuleBPClass = StaticLoadClass(UModule::StaticClass(),nullptr,
				TEXT("/Game/Blueprints/StatModifierSystem/Modules/EnemyModules/MBP_Enemy_AtkSpeedUp.MBP_Enemy_AtkSpeedUp_C"));
			break;
		}
		case EEnemyStarterModuleType::Move_Speed:
		{
			ModuleBPClass = StaticLoadClass(UModule::StaticClass(),nullptr,
				TEXT("/Game/Blueprints/StatModifierSystem/Modules/EnemyModules/MBP_Enemy_MoveSpeedUp.MBP_Enemy_MoveSpeedUp_C"));
			break;
		}
		case EEnemyStarterModuleType::DMG:
		{
			ModuleBPClass = StaticLoadClass(UModule::StaticClass(),nullptr,
				TEXT("/Game/Blueprints/StatModifierSystem/Modules/EnemyModules/MBP_Enemy_DMGUp.MBP_Enemy_DMGUp_C"));
			break;
		}
		default:
		{
			break;
		}
	}
	return ModuleBPClass;
}

void ASectorManager::HandleEnemiesSpawned(const TArray<AEnemyCharacterBase*>& SpawnedEnemies)
{
	URogueliteGameInstance* GameInstance = Cast<URogueliteGameInstance>(GetWorld()->GetGameInstance());
	
	if (GameInstance)
	{
		UDungeonManager* DungeonManager = GameInstance->GetSubsystem<UDungeonManager>();
		if (DungeonManager)
		{
			/*Enemies = SpawnedEnemies; //<-------------------- Handle new spawned enemies should be considered
			if (Enemies.Num() > 0)
			{
				if (DungeonManager->CurrentSector > 1)
				{
					//Enemies = AddStarterModulesToEnemies(DungeonManager->AllEnemyStarterModuleTypes, NewEnemies);
					Enemies = AddStarterModulesToEnemies(DungeonManager->AllEnemyStarterModuleTypes, Enemies);
					UE_LOG(LogTemp, Warning, TEXT("Number of enemies with modules: %d"), Enemies.Num());
				}
								
				CurrentWaveTotalNumberOfEnemies = Enemies.Num();
			}
			else
			{
				DungeonManager->AssignExits();
			}*/
			TArray<AEnemyCharacterBase*> NewEnemies = SpawnedEnemies;
			if (NewEnemies.Num() > 0)
			{
				if (EnemyWaveSpawnEntry.CurrentWave <= EnemyWaveSpawnEntry.Waves.Num())
				{
					//UE_LOG(LogTemp, Warning, TEXT("Enemies trying to spawn: %d"), NewEnemies.Num());
					if (IsScalable)
					{
						DungeonManager->UpdateAdditionalEnemySpawns();
					}
				
					if (DungeonManager->CurrentSector > 1)
					{
						UE_LOG(LogTemp, Warning, TEXT("Trying to add starter modules to new enemies. %d"), NewEnemies.Num());
						//Enemies = AddStarterModulesToEnemies(DungeonManager->AllEnemyStarterModuleTypes, NewEnemies);
						NewEnemies = AddStarterModulesToEnemies(DungeonManager->AllEnemyStarterModuleTypes, NewEnemies);
						//UE_LOG(LogTemp, Warning, TEXT("Number of enemies with modules: %d"), NewEnemies.Num());
					}
					Enemies.Append(NewEnemies);
					UE_LOG(LogTemp, Warning, TEXT("Appended %d enemies"), Enemies.Num());
					CurrentWaveTotalNumberOfEnemies = Enemies.Num();

					if (EnemyWaveSpawnEntry.CurrentWave >= EnemyWaveSpawnEntry.Waves.Num())
					{
						UE_LOG(LogTemp, Warning, TEXT("All Waves Spawned! Enemies: %d"), Enemies.Num());
						AllWavesSpawned = true;
					}
					//AllWavesSpawned = (EnemyWaveSpawnEntry.CurrentWave >= EnemyWaveSpawnEntry.Waves.Num());
				}
				else
				{
					UE_LOG(LogTemp, Warning, TEXT("No more Wave entries. Assigning Exits."));
					DungeonManager->AssignExits();
				}
			}
			else
			{
				UE_LOG(LogTemp, Warning, TEXT("0 enemies to spawn. Assigning Exits."));
				DungeonManager->AssignExits();
			}
		}
	}
}

bool ASectorManager::IsSectorCleared() const
{
	// If CurrentWave uses 1-based indexing, this check works
	//return (EnemyWaveSpawnEntry.CurrentWave >= EnemyWaveSpawnEntry.Waves.Num()) && (Enemies.Num() == 0);
	return (AllWavesSpawned && Enemies.Num() == 0) ||
		((EnemyWaveSpawnEntry.Waves.Num() == 0 || EnemyWaveSpawnEntry.Waves.Num() == 1) && Enemies.Num() == 0);
}

void ASectorManager::ClearSector()
{
	if (SectorCleared)
	{
		UE_LOG(LogTemp, Warning, TEXT("ClearSector called but sector already cleared!"));
		return;
	}
	SectorCleared = true;
	UE_LOG(LogTemp, Warning, TEXT("ClearSector CALLED! Spawning rewards."));

	URogueliteGameInstance* Instance = Cast<URogueliteGameInstance>(GetWorld()->GetGameInstance());
	UDungeonManager* DungeonManager = Instance->GetSubsystem<UDungeonManager>();
	if (DungeonManager)
	{
		FVector Origin = GetActorLocation();
		const float Radius = 50.f;

		UWorld* World = GetWorld();
		if (!World) return;

		const int32 NumItems = 3;
		for (int32 i = 0; i < NumItems; ++i)
		{
			float AngleRad = FMath::DegreesToRadians(i * (360.f / NumItems));
			FVector Offset = FVector(FMath::Cos(AngleRad) * Radius, FMath::Sin(AngleRad) * Radius, 0.f);
			FTransform SpawnTM;
			SpawnTM.SetLocation(Origin + Offset);

			World->SpawnActor<AActor>(Instance->PhysicalItem, SpawnTM);
		}
		DungeonManager->AssignExits();
	}
}
/*
#if WITH_EDITOR
void ASectorManager::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);

	const int32 TargetWaveCount = 3;

	if (SectorEnemySpawnData.Waves.Num() < TargetWaveCount)
	{
		while (SectorEnemySpawnData.Waves.Num() < TargetWaveCount)
		{
			SectorEnemySpawnData.Waves.Add(FEnemyWave());
		}

		// Mark the object as changed so the editor updates the view and serialization
		Modify();
		FProperty* Property = FindFProperty<FProperty>(ASectorManager::StaticClass(),
			GET_MEMBER_NAME_CHECKED(ASectorManager, SectorEnemySpawnData));
		if (Property)
		{
			FPropertyChangedEvent ChangeEvent(Property);
			PostEditChangeProperty(ChangeEvent);
		}
	}
}
#endif
*/




