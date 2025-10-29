// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RE_CPP_Grid/ItemDataProvider.h"
#include "Blueprint/UserWidget.h"
#include "ItemWidget.generated.h"

class USlateBrushAsset;
class UModule;
class IItemDataProvider;
class IInventoryInterface;
class UInventoryComponent;
class UCanvasPanel;
class USizeBox;
class UBorder;
class UImage;
class AItemBase;
class AMainCharacterClass;
UCLASS()
class GP3_FPS_ROGUELITE_API UItemWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI|Material")
	UMaterialInterface* BaseTilingMaterial;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta=(BindWidget), Category="UI")
	UCanvasPanel* Canvas;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta=(BindWidget), Category="UI")
	USizeBox* BackgroundSizeBox;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta=(BindWidget), Category="UI")
	UBorder* BackgroundBorder;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta=(BindWidget), Category="UI")
	UImage* ItemIcon;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta=(BindWidget), Category="UI")
	FLinearColor BackgroundColor = FLinearColor(0.0f, 0.0f, 0.0f, 0.5f);
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta=(BindWidget), Category="UI")
	FLinearColor BackgroundHoverColor = FLinearColor(0.07f, 0.0f, 0.0f, 0.2f);
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta=(BindWidget), Category="UI")
	FLinearColor BackgroundPressedColor = FLinearColor(0.0f, 0.0f, 0.0f, 0.5f);

	UPROPERTY(EditDefaultsOnly, Category="Border")
	USlateBrushAsset* BorderBrushAsset;

	UPROPERTY(EditAnywhere, Category="Outline")
	float OutlineThickness = 5.0f;
	UPROPERTY(EditAnywhere, Category="Outline")
	float OutlineExtension = 2.0f;

	UPROPERTY()
	TScriptInterface<IItemDataProvider> DataProvider;

	UPROPERTY(BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	UModule* ItemRef;

	UPROPERTY(BlueprintReadWrite)
	FVector2D Size;

	virtual void NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnMouseLeave(const FPointerEvent& InMouseEvent) override;

	virtual void NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent, UDragDropOperation*& OutOperation) override;
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual FReply NativeOnMouseButtonDoubleClick(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	virtual int32 NativePaint(
	const FPaintArgs& Args,
	const FGeometry& AllottedGeometry,
	const FSlateRect& MyCullingRect,
	FSlateWindowElementList& OutDrawElements,
	int32 LayerId,
	const FWidgetStyle& InWidgetStyle,
	bool bParentEnabled
) const override;


public:
    UModule* GetItemRef() const { return ItemRef; }

	void SetupWithDataProvider(TScriptInterface<IItemDataProvider> InDataProvider);
	void SetItemData(UModule* Item);
};
