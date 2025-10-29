// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "ItemDataProvider.generated.h"

class UModule;
class UInventoryComponent;
class AItemBase;

UINTERFACE()
class UItemDataProvider : public UInterface
{
	GENERATED_BODY()
};

class GP3_FPS_ROGUELITE_API IItemDataProvider
{
	GENERATED_BODY()

public:
	// Get inventory component for operations
	virtual UInventoryComponent* GetInventoryComponent() const = 0;

	// Get tile size for display
	virtual float GetTileSize() const = 0;

	// Handle item removal on drag
	virtual void OnItemDragStarted(UModule* Item) = 0;
};
