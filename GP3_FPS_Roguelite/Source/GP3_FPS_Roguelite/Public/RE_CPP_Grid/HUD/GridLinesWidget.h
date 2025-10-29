// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GridLinesWidget.generated.h"

class USlateBrushAsset;
/**
 * 
 */
UCLASS()
class GP3_FPS_ROGUELITE_API UGridLinesWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	// Editable in Blueprint, and you can bind or set on spawn
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Grid")
	int32 Columns = 10;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Grid")
	int32 Rows = 5;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Grid")
	float TileSize = 32.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Grid")
	float LineThickness = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Grid")
	FLinearColor LineColor;

	UPROPERTY(EditAnywhere, Category="Outline")
	float   OutlineThickness = 5.0f;
	UPROPERTY(EditAnywhere, Category="Outline")
	float   OutlineExtension = 2.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Outline")
	FLinearColor EdgeColor = FLinearColor::Black;
	UPROPERTY(EditDefaultsOnly, Category="Outline")
	USlateBrushAsset* BorderBrushAsset;

protected:
	// Override to draw your lines
	virtual int32 NativePaint(
		const FPaintArgs&        Args,
		const FGeometry&         AllottedGeometry,
		const FSlateRect&        MyCullingRect,
		FSlateWindowElementList& OutDrawingElements,
		int32                    LayerId,
		const FWidgetStyle&      InWidgetStyle,
		bool                     bParentEnabled
	) const override;
};
