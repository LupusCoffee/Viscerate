// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "StatModifierSystem//Module.h"
#include "InventoryComponent.generated.h"

class UInventoryGridWidget;
class AItemBase;

struct FItemPosition
{
	UPROPERTY()
	UModule* Item;

	UPROPERTY()
	FIntPoint Position;
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class GP3_FPS_ROGUELITE_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UInventoryComponent();
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	void DebugPrintInventory();

	UPROPERTY(EditAnywhere, Category = "IC Info | Inventory Columns")
	int32 Columns;

	UPROPERTY(EditAnywhere, Category = "IC Info | Inventory Rows")
	int32 Rows;

	UPROPERTY(EditAnywhere, Category = "IC Info | Inventory Tile Size")
	float TileSize;

	bool AddedItem = false;

	UInventoryGridWidget* InventoryGridWidgetReference;

	// Multiplayer
	UPROPERTY(ReplicatedUsing=OnRep_Items)
	TArray<UModule*> Items;

	UFUNCTION()
	void OnRep_Items();
	
	// Functions
	UFUNCTION(BlueprintCallable, Category = "IC Functions | Add Item")
	bool TryAddItem(TSubclassOf<UModule> ItemToAdd);
	bool TryAddItem(UModule* ItemToAdd);
	
	bool IsRoomAvailable(UModule* ItemToAdd, int32 Index);

	FIntPoint IndexToTile(int32 Index);

	bool IsTileValid(FIntPoint Tile);

	int32 TileToIndex(FIntPoint Tile);

	UModule* GetItemAtIndex(int32 Index);

	void AddItemAt(UModule* ItemToAdd, int32 Index);

	TArray<FItemPosition> GetAllItems();

	TArray<FItemPosition> GetItemArray();
	void ReplaceItemArray(const TArray<FItemPosition>& NewItems);
	void ResizeGrid(int32 NewRows, int32 NewColumns);

	void SetInventoryGridWidget(UInventoryGridWidget* GridWidgetReference);

	UFUNCTION(BlueprintCallable, Category = "IC Functions | Remove Item")
	bool RemoveItem(UModule* ItemToRemove);

	UFUNCTION(BlueprintCallable, Category = "IC Functions | Query")
	int32 GetItemCount(UModule* Item);

	void Refresh();

	void UpdateDimensions(int32 DimensionScale);

	UFUNCTION(BlueprintCallable, Category = "IC Functions | Query")
	bool IsItemExclusivityAvailable(UModule* ModuleToTest);

protected:

	TArray<FItemPosition> AllItems;
	
	virtual void BeginPlay() override;
};
