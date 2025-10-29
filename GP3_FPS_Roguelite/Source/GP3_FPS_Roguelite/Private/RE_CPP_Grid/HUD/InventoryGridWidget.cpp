// Fill out your copyright notice in the Description page of Project Settings.


#include "RE_CPP_Grid/HUD/InventoryGridWidget.h"
#include "RE_CPP_Grid/InventoryComponent.h"
#include "RE_CPP_Grid/InventoryComponentOwner.h"
#include "RE_CPP_Grid/ItemBase.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Components/CanvasPanelSlot.h"
#include "RE_CPP_Grid/HUD/ItemWidget.h"

void UInventoryGridWidget::NativeConstruct()
		{
	Super::NativeConstruct();

	// Get owning pawn generically
	OwningPawn = Cast<APawn>(GetOwningPlayerPawn());
	m_GunManagerSubSystem = GetGameInstance()->GetSubsystem<UGunManagerSubSystem>();
	
	if (!OwningPawn || !m_GunManagerSubSystem)
		return;


	// Try to get interface from pawn first
	InventoryInterface = Cast<IInventoryInterface>(OwningPawn);

	// If not on pawn, check for component implementing the interface
	if (!InventoryInterface)
	{
		UActorComponent* Component = OwningPawn->GetComponentByClass(UInventoryOwnerComponent::StaticClass());
		InventoryInterface = Cast<IInventoryInterface>(Component);
	}

	if (!InventoryInterface)
		return;

	// Get inventory component through interface
	InventoryComponent = InventoryInterface->Execute_GetInventoryComponent(
		InventoryInterface->_getUObject());
	if (!InventoryComponent)
		return;

	// After checks; do the setup here:
	SetIsFocusable(false);

	Columns = InventoryComponent->Columns;
	Rows = InventoryComponent->Rows;
	TileSize = InventoryComponent->TileSize;

	UpdateGridLines();

	float NewWidth = Columns * TileSize;
	float NewHeight = Rows * TileSize;

	LineStructData = new FLines();

	StartX = {};
	StartY = {};
	EndX = {};
	EndY = {};

	UCanvasPanelSlot* BorderAsCanvasSlot = UWidgetLayoutLibrary::SlotAsCanvasSlot(GridBorder);
	if (BorderAsCanvasSlot)
	{
		BorderAsCanvasSlot->SetSize(FVector2D(NewWidth, NewHeight));
	}

	CreateLineSegments(NewWidth, NewHeight);

	InventoryComponent->SetInventoryGridWidget(this);
}

UInventoryComponent* UInventoryGridWidget::GetInventoryComponent() const
{
	return InventoryComponent;
}

float UInventoryGridWidget::GetTileSize() const
{
	return TileSize;
}

void UInventoryGridWidget::OnItemDragStarted(UModule* Item)
{
	if (InventoryComponent && Item)
	{
		if (ARoguelikeGameState* RState = Cast<ARoguelikeGameState>(GetWorld()->GetGameState()))
		{
			RState->GetDelegateData()->GetOnSelectedItemDelegate()->Broadcast();
		}
		
		InventoryComponent->RemoveItem(Item);
		Refresh();
	}
}

void UInventoryGridWidget::ConsumeModule(UModule* Module)
{
	if (!Module || !InventoryComponent || m_GunManagerSubSystem->PlayerWeaponReachedMaxLevel()) return;

	// TODO - Implement this.

	Module->DectivateModule();

	UE_LOG(LogTemp, Warning, TEXT("MODULE WAS CONSUMED, WAZZAHHH"));

	Cast<ARoguelikeGameState>(GetWorld()->GetGameState())->GetDelegateData()->GetOnModuleConsumedDelegate()->Broadcast();
	InventoryComponent->RemoveItem(Module);
	Refresh();
}

void UInventoryGridWidget::UpdateDimensions(int32 NewDimensions)
{
	Rows = NewDimensions;
	Columns = NewDimensions;

	TileSize = 500 / NewDimensions;
}

// This function creates the line segments for the grid
void UInventoryGridWidget::CreateLineSegments(const float &Width, const float &Height)
{
	// Clear existing data
	StartX.Empty();
	StartY.Empty();
	EndX.Empty();
	EndY.Empty();

	if (LineStructData)
	{
		LineStructData->XLines.Empty();
		LineStructData->YLines.Empty();
	}

	// HORIZONTAL LINES
	for (int32 row = 0; row <= Rows; row++)
	{
		float Y = row * TileSize;

		// Start point (0, Y) to End point (Columns*TileSize, Y)
		StartX.Add(0.0f);
		StartY.Add(Y);
		EndX.Add(Width);
		EndY.Add(Y);
		
		if (LineStructData)
		{
			FVector2D Start(0.0f, Y);
			FVector2D End(Width, Y);
			LineStructData->YLines.Add(FLineSegment(Start, End));
		}
	}

	// VERTICAL LINES
	for (int32 col = 0; col <= Columns; col++)
	{
		float X = col * TileSize;

		// Start point (X, 0) to End point (X, Rows*TileSize)
		StartX.Add(X);
		StartY.Add(0.0f);
		EndX.Add(X);
		EndY.Add(Height);
		
		if (LineStructData)
		{
			FVector2D Start(X, 0.0f);
			FVector2D End(X, Height);
			LineStructData->XLines.Add(FLineSegment(Start, End));
		}
	}
}

// This function is called to set the inventory widget reference
void UInventoryGridWidget::SetInventoryWidget(UInventoryWidget* InInventoryWidget)
{
	InventoryWidgetReference = InInventoryWidget;
}




// This function is called to refresh the inventory grid
void UInventoryGridWidget::Refresh()
{
	if (!InventoryInterface || !InventoryComponent)
		return;

	UpdateGridLines();
	
	if (GridCanvasPanel)
	{
		GridCanvasPanel->ClearChildren();
	}
	
	TArray<FItemPosition> ItemPositions = InventoryComponent->GetAllItems();
	TSubclassOf<UUserWidget> ItemWidgetClass = InventoryInterface->Execute_GetItemWidgetClass(
		InventoryInterface->_getUObject());

	if (!ItemWidgetClass)
		return;
	
	for (const FItemPosition& ItemPos : ItemPositions)
	{
		if (!ItemPos.Item)
			continue;

		UUserWidget* NewItemWidget = CreateWidget(this, ItemWidgetClass);
		UItemWidget* TypedItemWidget = Cast<UItemWidget>(NewItemWidget);
		if (TypedItemWidget)
		{
			TScriptInterface<IItemDataProvider> DataProvider;
			DataProvider.SetObject(this);
			DataProvider.SetInterface(Cast<IItemDataProvider>(this));

			TypedItemWidget->SetupWithDataProvider(DataProvider);
			TypedItemWidget->SetItemData(ItemPos.Item);
		}
		
		int32 X = ItemPos.Position.X * InventoryComponent->TileSize;
		int32 Y = ItemPos.Position.Y * InventoryComponent->TileSize;

		UPanelSlot* NewPanelSlot = GridCanvasPanel->AddChild(NewItemWidget);
		UCanvasPanelSlot* CanvasSlot = Cast<UCanvasPanelSlot>(NewPanelSlot);
		if (CanvasSlot)
		{
			CanvasSlot->SetAutoSize(true);
			CanvasSlot->SetPosition(FVector2D(X, Y));
		}
	}
	
	if (GridCanvasPanel)
	{
		GridCanvasPanel->InvalidateLayoutAndVolatility();
	}
}


UInventoryGridWidget::~UInventoryGridWidget()
{
	// cleanup code if needed
	if (LineStructData)
	{
		delete LineStructData;
		LineStructData = nullptr;
	}
}

// This function is called when the drag operation is detected to be stopped outside the widget
bool UInventoryGridWidget::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent,
	UDragDropOperation* InOperation)
{
	if (!InOperation || !InOperation->Payload)
		return false;
	
	if (InOperation->Payload)
	{
		UModule* DroppedItem = Cast<UModule>(InOperation->Payload);
		
		if (ARoguelikeGameState* RState = Cast<ARoguelikeGameState>(GetWorld()->GetGameState()))
		{
			RState->GetDelegateData()->GetOnDeselectedItemDelegate()->Broadcast();
		}
		
		if (IsRoomAvailableForPayload(DroppedItem))
		{
			InventoryComponent->AddItemAt(DroppedItem, InventoryComponent->TileToIndex(DraggedItemTopLeftTile));
		}
		else
		{
			//sInventoryWidgetReference->DropItem(DroppedItem);

			DroppedItem->DectivateModule();
			
			InventoryComponent->RemoveItem(DroppedItem);

			InventoryComponent->TryAddItem(DroppedItem);
			
			// if (!InventoryComponent->TryAddItem(DroppedItem))
			// {
			// 	InventoryWidgetReference->DropItem(DroppedItem);
			//
			// 	InventoryComponent->RemoveItem(DroppedItem);
			// }
			// else
			// {
			// 	UE_LOG(LogTemp, Warning, TEXT("ADDED ITEM"));
			// }
		}
		Refresh();
		return true;
	}
	return false;
}

// This function is called when the mouse is over the widget
bool UInventoryGridWidget::NativeOnDragOver(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent,
	UDragDropOperation* InOperation)
{
	if (InOperation->Payload)
	{
		DraggedItem = Cast<UModule>(InOperation->Payload);

		FVector2D ScreenPosition = InDragDropEvent.GetScreenSpacePosition();
		FVector2D LocalPosition = InGeometry.AbsoluteToLocal(ScreenPosition);

		FVector2D GridStarterCoordinates = GridBorder->GetCachedGeometry().GetLocalPositionAtCoordinates(FVector2D(0.0f, 0.0f));
		FVector2D AdjustedPosition = LocalPosition - GridStarterCoordinates;

		FIntPoint ResultTile;

		if (bool Right_ = MousePositionInTileResult(AdjustedPosition).Right)
		{
			ResultTile.X = FMath::Clamp(DraggedItem->GetDimensions().X - 1, 0, DraggedItem->GetDimensions().X - 1);
		}
		else
		{
			ResultTile.X = FMath::Clamp(DraggedItem->GetDimensions().X, 0, DraggedItem->GetDimensions().X);
		}

		if (bool Down_ = MousePositionInTileResult(AdjustedPosition).Down)
		{
			ResultTile.Y = FMath::Clamp(DraggedItem->GetDimensions().Y - 1, 0, DraggedItem->GetDimensions().Y - 1);
		}
		else
		{
			ResultTile.Y = FMath::Clamp(DraggedItem->GetDimensions().Y, 0, DraggedItem->GetDimensions().Y);
		}

		DraggedItemTopLeftTile = FIntPoint(FMath::TruncToInt32(AdjustedPosition.X / InventoryComponent->TileSize),
			FMath::TruncToInt32(AdjustedPosition.Y / InventoryComponent->TileSize)) - (ResultTile / 2);

		return true;
	}
	return false;
}

// This function checks if there is room for the item in the inventory
bool UInventoryGridWidget::IsRoomAvailableForPayload(UModule* Item) const
{
	if (Item)
	{
		return InventoryComponent->IsRoomAvailable(Item, InventoryComponent->TileToIndex(DraggedItemTopLeftTile));
	}
	return false;
}

// This function checks if the mouse position is in the right or down half of the tile
FMousePositionInTile UInventoryGridWidget::MousePositionInTileResult(FVector2D MousePosition)
{
	MousePositionInTile.Right = fmod(MousePosition.X, InventoryComponent->TileSize) >
		(InventoryComponent->TileSize / 2.0f);
	MousePositionInTile.Down = fmod(MousePosition.Y, InventoryComponent->TileSize) >
		(InventoryComponent->TileSize / 2.0f);

	return MousePositionInTile;
}

// This function is called when the drag operation enters the widget
void UInventoryGridWidget::NativeOnDragEnter(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent,
	UDragDropOperation* InOperation)
{
	Super::NativeOnDragEnter(InGeometry, InDragDropEvent, InOperation);

	UDragDropOperation* DragOperation = Cast<UDragDropOperation>(InOperation);
	if (DragOperation)
	{
		StoredDragOperation = DragOperation;
	}
}
