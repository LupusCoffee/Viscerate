// Fill out your copyright notice in the Description page of Project Settings.


#include "RE_CPP_Grid/HUD/ItemWidget.h"

#include "RE_CPP_Grid/InventoryComponent.h"
#include "RE_CPP_Grid/InventoryComponentOwner.h"
#include "RE_CPP_Grid/InventoryInterface.h"
#include "RE_CPP_Grid/ItemBase.h"
#include "RE_CPP_Grid/ItemDataProvider.h"
#include "Blueprint/DragDropOperation.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/Border.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Image.h"
#include "Components/SizeBox.h"

void UItemWidget::SetupWithDataProvider(TScriptInterface<IItemDataProvider> InDataProvider)
{
	DataProvider = InDataProvider;
}


void UItemWidget::SetItemData(UModule* Item)
{
	if (!DataProvider.GetObject())
	{
		UE_LOG(LogTemp, Error, TEXT("No data provider set for ItemWidget"));
		return;
	}

	ItemRef = Item;

	if (!ItemRef)
	{
		UE_LOG(LogTemp, Error, TEXT("Invalid item reference"));
		return;
	}

	// Update visuals
	// TODO - IMPLEMENT TILING ITEM TEXTURES.

	if (!ItemIcon || !BaseTilingMaterial)
	{
		UE_LOG(LogTemp, Error, TEXT("Missing item icon or base tiling material"));
		return;
	}
	
	UMaterialInstanceDynamic* DynMat = UMaterialInstanceDynamic::Create(BaseTilingMaterial, this);
	if (!DynMat)
	{
		return;
	}

	// Apply it to the Image
	ItemIcon->SetBrushFromMaterial(DynMat);

	if (Item->IconTexture)
	{
		DynMat->SetTextureParameterValue(FName("TileTexture"), Item->IconTexture);
	}

	

	// Get tile size from provider
	float TileSize = DataProvider->GetTileSize();

	// Calculate size based on item dimensions
	Size = FVector2D(ItemRef->GetDimensions().X * TileSize,
					ItemRef->GetDimensions().Y * TileSize);

	// Update UI elements
	BackgroundSizeBox->SetWidthOverride(Size.X);
	BackgroundSizeBox->SetHeightOverride(Size.Y);

	// Update rotation
	FWidgetTransform Transform;
	ItemIcon->SetRenderTransform(Transform);

	// Center the icon
	UCanvasPanelSlot* ImageAsCanvasSlot = UWidgetLayoutLibrary::SlotAsCanvasSlot(ItemIcon);
	if (ImageAsCanvasSlot)
	{
		ImageAsCanvasSlot->SetSize(Size);
		ImageAsCanvasSlot->SetAlignment(FVector2D(0.5f, 0.5f));
		ImageAsCanvasSlot->SetPosition(FVector2D(0.0f, 0.0f));
	}
}

void UItemWidget::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseEnter(InGeometry, InMouseEvent);

	BackgroundBorder->SetBrushColor(BackgroundHoverColor);
}

void UItemWidget::NativeOnMouseLeave(const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseLeave(InMouseEvent);

	BackgroundBorder->SetBrushColor(BackgroundColor);
}

void UItemWidget::NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent,
	UDragDropOperation*& OutOperation)
{
	Super::NativeOnDragDetected(InGeometry, InMouseEvent, OutOperation);

	BackgroundBorder->SetBrushColor(BackgroundPressedColor);

	UDragDropOperation* DragOperation = NewObject<UDragDropOperation>();
	DragOperation->DefaultDragVisual = this;
	DragOperation->Payload = ItemRef;

	// Notify data provider about drag
	if (DataProvider.GetObject())
	{
		DataProvider->OnItemDragStarted(ItemRef);
	}

	OutOperation = DragOperation;
	this->RemoveFromParent();
}

FReply UItemWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	return FReply::Handled().DetectDrag(TakeWidget(), EKeys::LeftMouseButton);
}

FReply UItemWidget::NativeOnMouseButtonDoubleClick(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	return Super::NativeOnMouseButtonDoubleClick(InGeometry, InMouseEvent);
}

int32 UItemWidget::NativePaint(
	const FPaintArgs&        Args,
	const FGeometry&         AllottedGeometry,
	const FSlateRect&        MyCullingRect,
	FSlateWindowElementList& OutDrawElements,
	int32                    LayerId,
	const FWidgetStyle&      InWidgetStyle,
	bool                     bParentEnabled
) const
{
	int32 NewLayer = Super::NativePaint(
		Args, AllottedGeometry, MyCullingRect,
		OutDrawElements, LayerId,
		InWidgetStyle, bParentEnabled
	);

	FPaintContext PaintContext(
		AllottedGeometry, MyCullingRect,
		OutDrawElements, NewLayer,
		InWidgetStyle, bParentEnabled
	);

	const float T  = OutlineThickness;    
	const float E  = OutlineExtension;    
	const FVector2D ItemSize = AllottedGeometry.GetLocalSize();
	const FLinearColor Tint = FLinearColor::Black;
	USlateBrushAsset* Brush = BorderBrushAsset; // Doesnt really matter what this is tbf

	// TOP strip (extends up by E, out left/right by E)
	UWidgetBlueprintLibrary::DrawBox(
		PaintContext,
		FVector2D(-E,      -E),
		FVector2D(ItemSize.X + 2*E, T + E),
		Brush,
		Tint
	);

	// BOTTOM strip (extends down by E, out left/right by E)
	UWidgetBlueprintLibrary::DrawBox(
		PaintContext,
		FVector2D(-E,      ItemSize.Y - T),
		FVector2D(ItemSize.X + 2*E, T + E),
		Brush,
		Tint
	);

	// LEFT strip (extends left by E, up/down by E)
	UWidgetBlueprintLibrary::DrawBox(
		PaintContext,
		FVector2D(-E,      -E),
		FVector2D(T + E,   ItemSize.Y + 2*E),
		Brush,
		Tint
	);

	// RIGHT strip (extends right by E, up/down by E)
	UWidgetBlueprintLibrary::DrawBox(
		PaintContext,
		FVector2D(ItemSize.X - T, -E),
		FVector2D(T + E,      ItemSize.Y + 2*E),
		Brush,
		Tint
	);

	return NewLayer;
}


