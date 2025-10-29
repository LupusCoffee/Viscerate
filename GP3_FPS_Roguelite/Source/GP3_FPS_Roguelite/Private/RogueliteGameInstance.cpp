#include "RogueliteGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "MetaProgression/RogueliteProgressionSave.h"
#include "MetaProgression/UpgradeManager.h"
#include "StatModifierSystem/ModuleDatabase.h"

void URogueliteGameInstance::Init()
{
	Super::Init();

	ResetModuleAvailability();

	// Load if data exists, otherwise create new
	ProgressionSave = LoadOrCreateProgressionSave();
	if (!ProgressionSave)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to load or create ProgressionSave!"));
		return;
	}

	// Create UpgradeManager UObject
	UpgradeManager = NewObject<UUpgradeManager>(this, UUpgradeManager::StaticClass());
	if (!UpgradeManager)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to instantiate UpgradeManager!"));
		return;
	}

	// Give it the DataTable + SaveGame + this
	if (!UpgradeDefinitionsTable)
	{
		UE_LOG(LogTemp, Error, TEXT("UpgradeDefinitionsTable not set in GameInstance!"));
		return;
	}

	UpgradeManager->Initialize(UpgradeDefinitionsTable, ProgressionSave, this);
}

void URogueliteGameInstance::OnStart()
{
	Super::OnStart();

	GetOnMapStartDelegate()->Broadcast(GetWorld());
	FCoreUObjectDelegates::PostLoadMapWithWorld.AddUObject(this, &URogueliteGameInstance::OnMapLoaded);
}

void URogueliteGameInstance::OnMapLoaded(UWorld* LoadedWorld)
{
	GetOnMapStartDelegate()->Broadcast(LoadedWorld);
}

UGunData* URogueliteGameInstance::GetGunData() const
{
	return m_GunDataAsset;
}

TSubclassOf<UModule> URogueliteGameInstance::GetRandomModule()
{
	if (AvailableModules.Num() == 0)
	{
		ResetModuleAvailability();
	}

	const int32 Index = FMath::RandRange(0, AvailableModules.Num() - 1);
	TSubclassOf<UModule> Chosen = AvailableModules[Index];

	// remove so it can’t be chosen again this run
	AvailableModules.RemoveAt(Index);

	return Chosen;
}


TSubclassOf<UModule> URogueliteGameInstance::GetShopModule()
{
	const int32 ModuleCount = ModuleDatabase->Modules.Num();
	if (ModuleCount == 0)
	{
		return nullptr;
	}

	return ModuleDatabase->Modules[FMath::RandRange(0, ModuleCount - 1)];
}


void URogueliteGameInstance::ResetModuleAvailability()
{
	AvailableModules = ModuleDatabase->Modules;
}

void URogueliteGameInstance::UpdateGameInstanceWithNewGameStateReference(ARoguelikeGameState* GameState)
{
	if (GameState == nullptr) return;
	m_CurrentLevelGameState = GameState;
	SubscribeToDelegates();
}

void URogueliteGameInstance::SubscribeToDelegates()
{

}

void URogueliteGameInstance::UnsubscribeFromDelegates()
{

}

void URogueliteGameInstance::ResetInGameCurrency()
{
	InGameCurrency = 0;
}

void URogueliteGameInstance::Shutdown()
{
	Super::Shutdown();
	UnsubscribeFromDelegates();
}

URogueliteProgressionSave* URogueliteGameInstance::LoadOrCreateProgressionSave()
{
	if (UGameplayStatics::DoesSaveGameExist(ProgressionSlotName, 0))
	{
		USaveGame* Loaded = UGameplayStatics::LoadGameFromSlot(ProgressionSlotName, 0);
		URogueliteProgressionSave* Casted = Cast<URogueliteProgressionSave>(Loaded);
		if (Casted)
		{
			return Casted;
		}
		// If it fails, make a new
	}

	// No existing save - create new
	URogueliteProgressionSave* NewSave = Cast<URogueliteProgressionSave>(
		UGameplayStatics::CreateSaveGameObject(URogueliteProgressionSave::StaticClass())
	);
	// Immediately write it to disk (so the slot exists)
	if (NewSave)
	{
		UGameplayStatics::SaveGameToSlot(NewSave, ProgressionSlotName, 0);
	}
	return NewSave;
}

void URogueliteGameInstance::SaveProgressionToSlot()
{
	if (!ProgressionSave)
	{
		UE_LOG(LogTemp, Warning, TEXT("No ProgressionSave to write!"));
		return;
	}
	UGameplayStatics::SaveGameToSlot(ProgressionSave, ProgressionSlotName, 0);
}

int32 URogueliteGameInstance::GetBankedCoins() const
{
	if (!ProgressionSave)
	{
		UE_LOG(LogTemp, Warning, TEXT("GetBankedCoins called but ProgressionSave is null"));
		return 0;
	}
	return ProgressionSave->BankedCoins;
}

void URogueliteGameInstance::AddCoinsToBank(int32 Amount)
{
	if (!ProgressionSave)
	{
		UE_LOG(LogTemp, Warning, TEXT("SpendBankedCoins called but ProgressionSave is null"));
		return;
	}

	ProgressionSave->BankedCoins += Amount;
	UGameplayStatics::SaveGameToSlot(ProgressionSave, ProgressionSlotName, 0);
}
void URogueliteGameInstance::SpendBankedCoins(int32 Amount)
{
	if (!ProgressionSave)
	{
		UE_LOG(LogTemp, Warning, TEXT("SpendBankedCoins called but ProgressionSave is null"));
		return;
	}

	ProgressionSave->BankedCoins = FMath::Max(0, ProgressionSave->BankedCoins - Amount);
	UGameplayStatics::SaveGameToSlot(ProgressionSave, ProgressionSlotName, 0);
}

void URogueliteGameInstance::ResetProgressionData()
{
	if (!ProgressionSave)
	{
		UE_LOG(LogTemp, Warning, TEXT("ResetProgressionData called but ProgressionSave is null"));
		return;
	}

	// 1) Zero out all banked coins
	ProgressionSave->BankedCoins = 0;

	// 2) Reset every upgrade stat to level 0
	for (auto& Pair : ProgressionSave->CurrentLevels)
	{
		Pair.Value = 0;
	}

	// 3) Save immediately to disk
	UGameplayStatics::SaveGameToSlot(ProgressionSave, ProgressionSlotName, 0);

	// 4) Tell the UpgradeManager to mirror this reset (so it doesn't hold old levels in memory)
	if (UpgradeManager)
	{
		// The manager stores its own copy of CurrentLevels, so we re‐initialize it:
		UpgradeManager->Initialize(UpgradeDefinitionsTable, ProgressionSave, this);
	}

	UE_LOG(LogTemp, Log, TEXT("Progression data has been reset (levels=0, banked coins=0)."));
}

int32 URogueliteGameInstance::GetInGameCurrency() const
{
	return InGameCurrency;
}

void URogueliteGameInstance::AddInGameCurrency(int32 Amount)
{
	InGameCurrency += Amount;
}

void URogueliteGameInstance::SubtractInGameCurrency(int32 Amount)
{
	InGameCurrency -= Amount;

	if (InGameCurrency < 0) InGameCurrency = 0;
}
