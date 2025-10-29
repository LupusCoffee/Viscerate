// Fill out your copyright notice in the Description page of Project Settings.


#include "RE_CPP_Grid/ShopItemBase.h"

#include "RogueliteGameInstance.h"


// Sets default values
AShopItemBase::AShopItemBase()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AShopItemBase::BeginPlay()
{
	Super::BeginPlay();
	
}

bool AShopItemBase::TryPurchaseItem()
{
	if (Purchased) return true; // already purchased. jsut add to inventory
	
	if (!Instance)
	{
		UE_LOG(LogTemp, Error, TEXT("NO INSTANCE"));
		return false;
	}
	
	if (Instance->GetInGameCurrency() >= Cost)
	{
		UE_LOG(LogTemp, Error, TEXT("SUCCESSFULLY BOUGHT ITEM"));
		
		Purchased = true;
		
		return true;
	}

	UE_LOG(LogTemp, Error, TEXT("NOT ENOUGH MONEY FOR ITEM"));
	return false;
}

void AShopItemBase::GetRandomModule()
{
	if (GetWorld()->GetGameInstance()) {
		Instance = Cast<URogueliteGameInstance>(GetWorld()->GetGameInstance());
	}

	if (ModuleData)
	{
		return;
	}
	
	TSubclassOf<UModule> RandomClass = Instance->GetShopModule();
	
	if (UModule* NewModule = NewObject<UModule>(this, RandomClass))
	{
		SetModule(NewModule);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("ITEM DID NOT RECEIVE A MODULE"));
	}

	
	PingInteractPrompt(); // update interact prompt
}

// Called every frame
void AShopItemBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

