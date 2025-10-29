// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InventoryComponent.h"
#include "UObject/Interface.h"
#include "InventoryInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI, Blueprintable)
class UInventoryInterface : public UInterface
{
	GENERATED_BODY()
};

class GP3_FPS_ROGUELITE_API IInventoryInterface
{
	GENERATED_BODY()

public:
	// Get the Inventory Component
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Inventory")
	UInventoryComponent* GetInventoryComponent();

	// Can this actor Interact with Inventories
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Inventory")
	bool CanInteractWithInventory(AActor* Interactor);

	// Get the item widget class to use
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Inventory")
	TSubclassOf<UUserWidget> GetItemWidgetClass();

	// Get the inventory grid widget class to use
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Inventory")
	TSubclassOf<UUserWidget> GetInventoryGridWidgetClass();

	// Toggle inventory visibility
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Inventory")
	void ToggleInventoryVisibility();

	// Refresh inventory display
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Inventory")
	void RefreshInventoryDisplay();
};
