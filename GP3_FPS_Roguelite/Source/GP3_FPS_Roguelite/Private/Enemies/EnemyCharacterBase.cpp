#include "Enemies/EnemyCharacterBase.h"

#include "Kismet/GameplayStatics.h"
#include "Worldgen/DungeonManager.h"
#include "Worldgen/SectorManager.h"


AEnemyCharacterBase::AEnemyCharacterBase()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AEnemyCharacterBase::BeginPlay()
{
	Super::BeginPlay();

	if (!GetWorld()->GetFirstPlayerController()) return;
	Player = GetWorld()->GetFirstPlayerController()->GetPawn();
}

void AEnemyCharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AEnemyCharacterBase::Destroyed()
{
	Super::Destroyed();

	//Fucked with the code for some reason
	//Works now???
	AActor* FoundSectorManager = UGameplayStatics::GetActorOfClass(GetWorld(), ASectorManager::StaticClass());
	if (FoundSectorManager)
	{
		ASectorManager* SectorManager = Cast<ASectorManager>(FoundSectorManager);
		if (SectorManager)
		{
			SectorManager->RemoveEnemy(this);
			UE_LOG(LogTemp, Warning, TEXT("Current number of enemies: %d"), SectorManager->GetNumberOfEnemies());
		}
	}
}
