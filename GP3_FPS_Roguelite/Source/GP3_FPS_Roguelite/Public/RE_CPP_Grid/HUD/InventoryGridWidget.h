// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

// Imported
#include "Blueprint/UserWidget.h"
#include "Components/Border.h"
#include "Components/CanvasPanel.h"
#include "RE_CPP_Grid/InventoryDataStructs.h"
#include "RE_CPP_Grid/ItemDataProvider.h"

// Engine
#include "CoreMinimal.h"
#include "InventoryWidget.h"
#include "Subsystems/GunManagerSubSystem.h"
#include "InventoryGridWidget.generated.h"

class UTextBlock;
class IInventoryInterface;
class AItemBase;
class AMainCharacterClass;
class UInventoryComponent;
class UCanvasPanel;
class UBorder;

UCLASS()
class UInventoryGridWidget : public UUserWidget, public IItemDataProvider
{
	GENERATED_BODY()

public:
	virtual ~UInventoryGridWidget();

	void Refresh();

	virtual UInventoryComponent* GetInventoryComponent() const override;

	void SetInventoryWidget(UInventoryWidget* InInventoryWidget);

	virtual float GetTileSize() const override;
	virtual void OnItemDragStarted(UModule* Item) override;

	void ConsumeModule(UModule* Module);

	/** @return number of columns in the grid */
	UFUNCTION(BlueprintCallable, Category="Grid")
	int32 GetGridColumns() const { return Columns; }

	/** @return number of rows in the grid */
	UFUNCTION(BlueprintCallable, Category="Grid")
	int32 GetGridRows() const { return Rows; }

	/** @return size of one tile */
	UFUNCTION(BlueprintCallable, Category="Grid")
	float GetGridTileSize() const { return TileSize; }

	UFUNCTION(BlueprintImplementableEvent, Category="Grid")
	void UpdateGridLines();

	UFUNCTION(BlueprintCallable, Category="Grid")
	void UpdateDimensions(int32 NewDimensions);
protected:

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta=(BindWidget), Category="UI")
	UCanvasPanel* Canvas;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta=(BindWidget), Category="UI")
	UBorder* GridBorder;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta=(BindWidget), Category="UI")
	UCanvasPanel* GridCanvasPanel;

	UPROPERTY()
	APawn* OwningPawn;

	UPROPERTY()
	UGunManagerSubSystem* m_GunManagerSubSystem = nullptr;

	IInventoryInterface* InventoryInterface;

	UInventoryComponent* InventoryComponent;

	UInventoryWidget* InventoryWidgetReference;

	UModule* ItemRef;

	UPanelSlot* PanelSlot;

	int32 Columns;
	int32 Rows;
	float TileSize;

	FLines* LineStructData;

	TArray<float> StartX;
	TArray<float> StartY;
	TArray<float> EndX;
	TArray<float> EndY;

	FMousePositionInTile MousePositionInTile;

	UDragDropOperation* StoredDragOperation;

	UModule* DraggedItem;

	FIntPoint DraggedItemTopLeftTile;
	// Functions
	virtual void NativeConstruct() override;

	void CreateLineSegments(const float &NewWidth, const float &NewHeight);

	// virtual int32 NativePaint(const FPaintArgs& Args,
	// 	const FGeometry& AllottedGeometry,
	// 	const FSlateRect& MyCullingRect,
	// 	FSlateWindowElementList& OutDrawingElements,
	// 	int32 LayerId,
	// 	const FWidgetStyle& InWidgetStyle,
	// 	bool bParentEnabled) const override;

	bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;

	bool NativeOnDragOver(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;

	bool IsRoomAvailableForPayload(UModule* Item) const;

	FMousePositionInTile MousePositionInTileResult(FVector2D MousePosition);
	
	void NativeOnDragEnter(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;

};
