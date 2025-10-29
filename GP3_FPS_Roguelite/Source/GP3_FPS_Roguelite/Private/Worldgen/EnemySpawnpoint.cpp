// Fill out your copyright notice in the Description page of Project Settings.


#include "Worldgen/EnemySpawnpoint.h"

// TODO - Maybe add what enemy types can spawn at each spawnpoint?

// Sets default values
AEnemySpawnpoint::AEnemySpawnpoint()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AEnemySpawnpoint::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AEnemySpawnpoint::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

