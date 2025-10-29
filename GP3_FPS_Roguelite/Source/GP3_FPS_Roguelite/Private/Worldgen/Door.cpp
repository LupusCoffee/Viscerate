// Fill out your copyright notice in the Description page of Project Settings.


#include "Worldgen/Door.h"
#include "UObject/UnrealType.h"

#include "PlayerCharacter.h"
#include "Components/TextRenderComponent.h"
#include "Worldgen/DungeonManager.h"


void ADoor::NotifyActorBeginOverlap(AActor* OtherActor)
{
	Super::NotifyActorBeginOverlap(OtherActor);

	if (TargetAddress == ESectorType::Unassigned) return;
	if (TriggerDoorOnce) return;
	if (!SectorCleared) return;
	
	if (Cast<APlayerCharacter>(OtherActor))
	{
		if ( UGameInstance* GI = GetGameInstance() )
		{
			if ( UDungeonManager* DM = GI->GetSubsystem<UDungeonManager>() )
			{
				TriggerDoorOnce = true;
				DM->SaveModulesBackup();
				UE_LOG(LogTemp, Warning, TEXT("Door Target Address: %s"), *StaticEnum<ESectorType>()->GetNameStringByValue(static_cast<int64>(TargetAddress)));

				if (DM->CurrentSector != 0 && TargetAddress == ESectorType::Fight &&
					EnemyStarterModuleType != EEnemyStarterModuleType::None)
				{
					UE_LOG(LogTemp, Warning, TEXT("ADDING MODULE %s"), *StaticEnum<EEnemyStarterModuleType>()->GetNameStringByValue(static_cast<int64>(EnemyStarterModuleType)));
					DM->AddEnemyStarterModule(EnemyStarterModuleType);
					//DM->SpawnNewSector(TargetAddress);
				}
				OnPlayerEnteredDoor(); // In blueprints
			}
		}
	}
}

// Sets default values
ADoor::ADoor()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

void ADoor::BeginPlay()
{
	Super::BeginPlay();

	DisplayAddress();
	DisplayEnemyBuff();
}

void ADoor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

ESectorType ADoor::GetTargetAddress()
{
	return TargetAddress;
}

EEnemyStarterModuleType ADoor::GetEnemyStarterModuleType() const
{
	return EnemyStarterModuleType;
}

// Display door destination
void ADoor::DisplayAddress()
{
	FString AddressString = TEXT("");
	if(TargetAddress == ESectorType::Unassigned)
	{
		AddressString = TEXT("Locked Exit");
	}
	else
	{
		const UEnum* EnumPtr = StaticEnum<ESectorType>();
		AddressString = EnumPtr
			? EnumPtr->GetDisplayNameTextByValue((int64)TargetAddress).ToString()
			: TEXT("[Unknown Address]");
	}
	
	UpdateAddressDisplay(AddressString);
}

void ADoor::DisplayEnemyBuff()
{
	FString EnemyBuffString;

	switch (EnemyStarterModuleType) {
		case EEnemyStarterModuleType::None: {
			EnemyBuffString = TEXT("");
			break;
		} case EEnemyStarterModuleType::HP: {
			EnemyBuffString = TEXT("Enemy +20% Health Up");
			break;
		} case EEnemyStarterModuleType::Poise_Bar: {
			EnemyBuffString = TEXT("Enemy +20% Poise Bar Up");
			break;
		} case EEnemyStarterModuleType::Atk_Speed: {
			EnemyBuffString = TEXT("Enemy +20% Atk Speed Up");
			break;
		} case EEnemyStarterModuleType::Move_Speed: {
			EnemyBuffString = TEXT("Enemy +20% Move Speed Up");
			break;
		} case EEnemyStarterModuleType::DMG: {
			EnemyBuffString = TEXT("Enemy +20% DMG Up");
			break;
		} default: {
			EnemyBuffString = TEXT("[Unknown Enemy Buff]");
			break;
		}
	}
	
	UpdateEnemyBuffDisplay(EnemyBuffString);
}

//probably has to be changed for the enemy stat modifiers
bool ADoor::SetTargetAddress(ESectorType NewAddress)
{
	// store the enum
	TargetAddress = NewAddress;

	DisplayAddress();
    
	return true;
}

void ADoor::SetEnemyStarterModuleType(const EEnemyStarterModuleType Type)
{
	EnemyStarterModuleType = Type;
}

bool ADoor::SetTargetAddressAsFightRoom(EEnemyStarterModuleType Type)
{
	TargetAddress = ESectorType::Fight;
	EnemyStarterModuleType = Type;
	
	DisplayAddress();
	DisplayEnemyBuff();
	
	return true;
}
