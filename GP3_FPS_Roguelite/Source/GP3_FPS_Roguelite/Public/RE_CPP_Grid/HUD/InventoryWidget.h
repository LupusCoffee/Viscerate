// Fill out your copyright notice in the Description page of Project Settings.
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/HorizontalBox.h"
#include "Components/StackBox.h"
#include "InventoryWidget.generated.h"

class UTextBlock;
class UModule;
class UInventoryComponent;
class UInventoryGridWidget;
class IInventoryInterface;
class UCanvasPanel;
class UBorder;
class UBackgroundBlur;
class AMainCharacterClass;
class AItemBase;

UCLASS()
class UInventoryWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="UI")
	UCanvasPanel* Canvas;

	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="UI")
	UBorder* BackgroundBorder;

	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="UI")
	UBackgroundBlur* Blur;

	UPROPERTY(VisibleAnywhere, meta=(BindWidget), Category="UI")
	UHorizontalBox* HorizontalBox;

	UPROPERTY(VisibleAnywhere, Category="UI")
	TArray<UInventoryGridWidget*> GridWidgets;

	AItemBase* SpawnedItem;

	bool DropItem(UModule* ItemToDrop);

	UFUNCTION(BlueprintCallable)
	UInventoryGridWidget* AddInventoryGrid(UInventoryComponent* InventoryComponent, float SizeRatio = 0.5f);

	UFUNCTION(BlueprintCallable)
	void ClearGrids();

	UPROPERTY()
	UInventoryGridWidget* CurrentGridWidget;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* ConsumeText;

	UFUNCTION(BlueprintImplementableEvent)
	void OnInventoryOpened();

	UFUNCTION(BlueprintImplementableEvent)
	void OnInventoryClosed();
	
protected:
	UPROPERTY()
	APawn* OwningPawn;

	IInventoryInterface* InventoryInterface;

	virtual void NativeConstruct() override;

	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	virtual bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;
};
