// Fill out your copyright notice in the Description page of Project Settings.


#include "MetaShop.h"


// Sets default values
AMetaShop::AMetaShop()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AMetaShop::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AMetaShop::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

