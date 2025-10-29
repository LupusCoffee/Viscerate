#include "Enemies/AiEnemyController.h"
#include "Enemies/EnemyCharacterBase.h"


AAiEnemyController::AAiEnemyController()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AAiEnemyController::BeginPlay()
{
	Super::BeginPlay();

	//start state tree of my pawn
	if (!GetPawn()) return;
	AEnemyCharacterBase* EnemyPawn = Cast<AEnemyCharacterBase>(GetPawn());
	//if (Pawn) Pawn->GetStateTree().Start();
}

void AAiEnemyController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

FVector AAiEnemyController::GetTargetLocation()
{
	return FVector(GetPawn()->GetActorLocation());
}

