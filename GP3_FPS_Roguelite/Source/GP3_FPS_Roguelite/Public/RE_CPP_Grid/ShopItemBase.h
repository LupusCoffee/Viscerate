// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ItemBase.h"
#include "ShopItemBase.generated.h"

UCLASS()
class GP3_FPS_ROGUELITE_API AShopItemBase : public AItemBase
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AShopItemBase();

	UFUNCTION(BlueprintCallable)
	bool TryPurchaseItem();
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 Cost;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	bool Purchased;

	void GetRandomModule() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
