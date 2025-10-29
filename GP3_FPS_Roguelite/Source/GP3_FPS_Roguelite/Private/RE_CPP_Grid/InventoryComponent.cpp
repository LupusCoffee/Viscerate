// Fill out your copyright notice in the Description page of Project Settings.


#include "RE_CPP_Grid/InventoryComponent.h"

#include "RogueliteGameInstance.h"
#include "RE_CPP_Grid/ItemBase.h"
#include "RE_CPP_Grid/HUD/InventoryGridWidget.h"
#include "Worldgen/DungeonManager.h"

// Sets default values for this component's properties
UInventoryComponent::UInventoryComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
}

bool UInventoryComponent::IsItemExclusivityAvailable(UModule* ModuleToTest)
{
	// return true if none, no exclusivity
	if (ModuleToTest->GetExclusivityType() == Ex_None)
	{
		return true;
	}

	for (UModule* Module : Items)
	{
		if (!Module) continue;

		if (Module->GetWeaponType() == ModuleToTest->GetWeaponType()
			&& Module->GetExclusivityType() == ModuleToTest->GetExclusivityType())
		{
			// Found a conflicting module
			return false;
		}
	}

	// No conflicts found
	return true;
}


// Called when the game starts
void UInventoryComponent::BeginPlay()
{
	Super::BeginPlay();

	int NewSize = Columns == 0 ? 1 : Columns;
	TileSize = 500 / NewSize;
}

// Called every frame
void UInventoryComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}


void UInventoryComponent::DebugPrintInventory()
{
	UE_LOG(LogTemp, Warning, TEXT("Inventory Contents:"));
	for (int32 y = 0; y < Rows; y++)
	{
		FString RowStr;
		for (int32 x = 0; x < Columns; x++)
		{
			int32 idx = TileToIndex(FIntPoint(x, y));
			if (Items.IsValidIndex(idx) && Items[idx])
			{
				RowStr.Append(TEXT("X"));
			}
			else
			{
				RowStr.Append(TEXT("O"));
			}
		}
		UE_LOG(LogTemp, Warning, TEXT("%s"), *RowStr);
	}
}

void UInventoryComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
}

#include "Engine/Engine.h" // for GEngine
#include "Engine/World.h"  // for GetWorld()

bool UInventoryComponent::TryAddItem(TSubclassOf<UModule> ItemToAdd)
{
	URogueliteGameInstance* Instance = Cast<URogueliteGameInstance>(GetWorld()->GetGameInstance());
	if (!Instance) return false;

	UDungeonManager* DM = Instance->GetSubsystem<UDungeonManager>();
	if (!DM) return false;

	if (!ItemToAdd) return false;

	UModule* ModuleRef = DM->MakeModulePersistent(ItemToAdd);
	
    // Inventory completely empty?
    if (this->AllItems.IsEmpty())
    {
        UE_LOG(LogTemp, Display, TEXT("Inventory is empty!"));
    }

    // Null-item check
    if (!ItemToAdd)
    {
        UE_LOG(LogTemp, Warning, TEXT("TryAddItem called with null ItemToAdd"));
        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("ERROR: No item to add!"));
        }
        return false;
    }

    // Try each slot
    for (int32 i = 0; i < Items.Num(); i++)
    {
        if (GEngine)
        {
            FString NameMsg = FString::Printf(TEXT("Checking slot %d for space..."), i);
            GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Cyan, NameMsg);
        }

        if (IsRoomAvailable(ModuleRef, i))
        {
            // room found
            AddItemAt(ModuleRef, i);

        	// Run equip event if valid, for examplé
        	ModuleRef->ActivateModule(this->GetOwner(), Cast<ARoguelikeGameState>(GetWorld()->GetGameState()));

            UE_LOG(LogTemp, Log, TEXT("Added ITEM %s to slot %d"), *ItemToAdd->GetName(), i);
            if (GEngine)
            {
                FString ItemNameMsg = FString::Printf(TEXT("Added %s to slot %d"), *ItemToAdd->GetName(), i);
                GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, ItemNameMsg);
            }

            // Optional: print full inventory state
            DebugPrintInventory();
            return true;
        }
    }

	DM->PlayerEquippedModules.Remove(ModuleRef);
	
    // No slots available
    UE_LOG(LogTemp, Warning, TEXT("No room available for %s"), *ItemToAdd->GetName());
    if (GEngine)
    {
        FString Noroommsg = FString::Printf(TEXT("No room for %s!"), *ItemToAdd->GetName());
        GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, Noroommsg);
    }
    return false;
}

bool UInventoryComponent::TryAddItem(UModule* ItemToAdd)
{
    // Null-item check
    if (!ItemToAdd)
    {
        UE_LOG(LogTemp, Warning, TEXT("TryAddItem called with null ItemToAdd"));
        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("ERROR: No item to add!"));
        }
        return false;
    }

    // Try each slot
    for (int32 i = 0; i < Items.Num(); i++)
    {
        if (GEngine)
        {
            FString Msg = FString::Printf(TEXT("Checking slot %d for space..."), i);
            GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Cyan, Msg);
        }

        if (IsRoomAvailable(ItemToAdd, i))
        {
            // room found
            AddItemAt(ItemToAdd, i);

        	// Run equip event if valid, for examplé
        	ItemToAdd->ActivateModule(this->GetOwner(), Cast<ARoguelikeGameState>(GetWorld()->GetGameState()));

            UE_LOG(LogTemp, Log, TEXT("Added %s to slot %d"), *ItemToAdd->GetName(), i);
            if (GEngine)
            {
                FString Msg = FString::Printf(TEXT("Added %s to slot %d"), *ItemToAdd->GetName(), i);
                GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, Msg);
            }
        	
            return true;
        }
    }

    // No slots available
    UE_LOG(LogTemp, Warning, TEXT("No room available for %s"), *ItemToAdd->GetName());
    if (GEngine)
    {
        FString Msg = FString::Printf(TEXT("No room for %s!"), *ItemToAdd->GetName());
        GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, Msg);
    }
    return false;
}


bool UInventoryComponent::IsRoomAvailable(UModule* ItemToAdd, int32 Index)
{
	FIntPoint Dim  = ItemToAdd->GetDimensions();
	FIntPoint Tile = IndexToTile(Index);

	for (int32 x = Tile.X; x < Tile.X + Dim.X; ++x)
	{
		for (int32 y = Tile.Y; y < Tile.Y + Dim.Y; ++y)
		{
			// Checks if outside the grid
			if (!IsTileValid(FIntPoint(x, y)))
				return false;

			// Check if tile is empty
			int32 ThisIndex = TileToIndex(FIntPoint(x, y));
			if (GetItemAtIndex(ThisIndex))
				return false;
		}
	}
	return true;
}


FIntPoint UInventoryComponent::IndexToTile(int32 Index)
{
	return FIntPoint(Index % Columns, Index / Columns);
}

bool UInventoryComponent::IsTileValid(FIntPoint Tile)
{
	if (Tile.X >= 0 && Tile.Y >= 0 && Tile.X < Columns && Tile.Y < Rows)
	{
		return true;
	}
	return false;
}

int32 UInventoryComponent::TileToIndex(FIntPoint Tile)
{
	// Validate tile coordinates before conversion
	if (!IsTileValid(Tile))
	{
		UE_LOG(LogTemp, Warning, TEXT("Attempted to convert invalid tile: %s"), *Tile.ToString());
		return INDEX_NONE;
	}

	return Tile.X + Tile.Y * Columns;
}

UModule* UInventoryComponent::GetItemAtIndex(int32 Index)
{
	if (Items.IsValidIndex(Index))
	{
		return Items[Index];
	}
	return nullptr;
}

void UInventoryComponent::AddItemAt(UModule* ItemToAdd, int32 Index)
{
	FIntPoint Dimensions = ItemToAdd->GetDimensions();
	UE_LOG(LogTemp, Warning, TEXT("Tile dimensions: %s"), *Dimensions.ToString());
	
	FIntPoint Tile = IndexToTile(Index);

	for (int32 i = Tile.X; i <= Tile.X + Dimensions.X -1; i++)
	{
		for (int32 j = Tile.Y; j <= Tile.Y + Dimensions.Y -1; j++)
		{
			Items[TileToIndex(FIntPoint(i, j))] = ItemToAdd;
		}
	}

	AddedItem = true;
}

TArray<FItemPosition> UInventoryComponent::GetAllItems()
{
	AllItems.Empty();

	for (int32 i = 0; i < Items.Num(); i++)
	{
		if (Items[i])
		{
			// Check if this is the top-left corner of an item
			FIntPoint CurrentTile = IndexToTile(i);
			bool IsTopLeftCorner = true;

			// Check if there's same item to the left or above
			if (CurrentTile.X > 0 && Items[TileToIndex(FIntPoint(CurrentTile.X-1, CurrentTile.Y))] == Items[i])
				IsTopLeftCorner = false;

			if (CurrentTile.Y > 0 && Items[TileToIndex(FIntPoint(CurrentTile.X, CurrentTile.Y-1))] == Items[i])
				IsTopLeftCorner = false;

			if (IsTopLeftCorner)
			{
				FItemPosition NewPosition;
				NewPosition.Item = Items[i];
				NewPosition.Position = CurrentTile;
				AllItems.Add(NewPosition);
			}
		}
	}
	return AllItems;
}

TArray<FItemPosition> UInventoryComponent::GetItemArray()
{
	return AllItems;
}

void UInventoryComponent::ReplaceItemArray(const TArray<FItemPosition>& NewItems)
{
	// 1) Reset the grid
	const int32 Total = Rows * Columns;
	Items.Init(nullptr, Total);

	// 2) Stamp each module back in
	for (const FItemPosition& IP : NewItems)
	{
		UModule* M = IP.Item;
		FIntPoint TL = IP.Position;
		if (!M || TileToIndex(TL) == INDEX_NONE)
			continue;

		FIntPoint Dim = M->GetDimensions();
		for (int dx = 0; dx < Dim.X; ++dx)
			for (int dy = 0; dy < Dim.Y; ++dy)
			{
				FIntPoint T = TL + FIntPoint(dx, dy);
				if (IsTileValid(T))
					Items[TileToIndex(T)] = M;
			}
	}

	// 3) Update
	Refresh();
	DebugPrintInventory();
}

void UInventoryComponent::ResizeGrid(int32 NewRows, int32 NewColumns)
{
	TArray<FItemPosition> OldItems = GetAllItems();
	
	Rows = NewRows;
	Columns = NewColumns;
	
	ReplaceItemArray(OldItems);
	
	if (InventoryGridWidgetReference)
		InventoryGridWidgetReference->Refresh();
}



void UInventoryComponent::SetInventoryGridWidget(UInventoryGridWidget* GridWidgetReference)
{
	if (GridWidgetReference)
	{
		InventoryGridWidgetReference = GridWidgetReference;
	}
}

bool UInventoryComponent::RemoveItem(UModule* ItemToRemove)
{
	if (!ItemToRemove) return false;

	for (int32 i = 0; i < Items.Num(); i++)
	{
		if (Items[i] == ItemToRemove)
		{
			Items[i] = nullptr;
		}
	}

	// ✅ Remove from equipped modules and deactivate
	URogueliteGameInstance* Instance = Cast<URogueliteGameInstance>(GetWorld()->GetGameInstance());
	if (Instance)
	{
		UDungeonManager* DM = Instance->GetSubsystem<UDungeonManager>();
		if (DM)
		{
			DM->PlayerEquippedModules.Remove(ItemToRemove);
		}
	}

	return true;
}


int32 UInventoryComponent::GetItemCount(UModule* Item)
{
	if (!Item)
		return 0;

	int32 Count = 0;
	for (UModule* InventoryItem: Items)
	{
		if (InventoryItem == Item)
		{
			++Count;
		}
	}
	return Count;
}

void UInventoryComponent::Refresh()
{
	// When items are replicated, refresh the UI
	if (InventoryGridWidgetReference)
	{
		InventoryGridWidgetReference->Refresh();
	}
}

void UInventoryComponent::UpdateDimensions(int32 DimensionScale)
{
	TArray<FItemPosition> OldItems = GetAllItems();
	
	Rows = DimensionScale;
	Columns = DimensionScale;

	TileSize = 500 / DimensionScale;

	int32 TotalSlots = DimensionScale * DimensionScale;
	Items.SetNum(TotalSlots);

	ReplaceItemArray(OldItems);

	if (InventoryGridWidgetReference)
	{
		InventoryGridWidgetReference->UpdateDimensions(DimensionScale);
		InventoryGridWidgetReference->Refresh();
	}
}

void UInventoryComponent::OnRep_Items()
{
	// When items are replicated, refresh the UI
	if (InventoryGridWidgetReference)
	{
		InventoryGridWidgetReference->Refresh();
	}
}
