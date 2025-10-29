// Fill out your copyright notice in the Description page of Project Settings.


#include "RE_CPP_Grid/ItemBase.h"

#include "RogueliteGameInstance.h"
#include "Components/SphereComponent.h"
#include "StatModifierSystem/Module.h"
#include "Worldgen/DungeonManager.h"


// Sets default values
AItemBase::AItemBase()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Sphere = CreateDefaultSubobject<USphereComponent>(TEXT("Sphere"));

	RootComponent = Sphere;

	FloatingMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FloatingMesh"));
	FloatingMesh->SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void AItemBase::BeginPlay()
{
	Super::BeginPlay();

	GetRandomModule();
	
	ElapsedTime = FMath::RandRange(0, 10);
}

void AItemBase::GetRandomModule()
{
	if (GetWorld()->GetGameInstance()) {
		Instance = Cast<URogueliteGameInstance>(GetWorld()->GetGameInstance());
	}

	if (ModuleData)
	{
		return;
	}
	
	TSubclassOf<UModule> RandomClass = Instance->GetRandomModule();
	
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
void AItemBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	ElapsedTime += DeltaTime;

	const float FloatAmplitude = 10.0f;
	const float FloatSpeed = 2.0f;

	FVector NewLocation = FloatingMesh->GetRelativeLocation();
	NewLocation.Z = FMath::Sin(ElapsedTime * FloatSpeed) * FloatAmplitude;

	FloatingMesh->SetRelativeLocation(NewLocation);
}

FIntPoint AItemBase::GetDimensions() const
{
	if (isRotated)
	{
		// On rotation, invert X<->Y
		return FIntPoint(Dimensions.Y, Dimensions.X);
	}
	return Dimensions;
}


UTexture2D* AItemBase::GetIcon() const
{
	return Icon;
}


bool AItemBase::GetIsRotated()
{
	return isRotated;
}

void AItemBase::RotateItem()
{
	isRotated = !isRotated;
}

FString AItemBase::GetModuleName()
{
	if (ModuleData)
	{
		UE_LOG(LogTemp, Warning, TEXT("GETTING MODULE NAME: %s"), *ModuleData->GetName());
		return ModuleData->GetModuleName();
	}

	UE_LOG(LogTemp, Warning, TEXT("MODULE HAS NO NAME..."));

	return TEXT("");
}

FString AItemBase::GetModuleDescription()
{
	if (ModuleData)
	{
		return ModuleData->GetModuleDescription();
	}

	return TEXT("");
}

FIntPoint AItemBase::GetModuleDimensions()
{
	if (ModuleData)
	{
		return ModuleData->GetDimensions();
	}

	return FIntPoint(2, 2);
}

UModule* AItemBase::GetModule()
{
	if (ModuleData)
	{
		return ModuleData;
	}

	return nullptr;
}

void AItemBase::SetModule(UModule* InModule)
{
	if (InModule)
	{
		ModuleData = InModule;
		PingInteractPrompt();
	}
}
