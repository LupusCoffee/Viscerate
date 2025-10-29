// Fill out your copyright notice in the Description page of Project Settings.


#include "RE_CPP_Grid/HUD/GridLinesWidget.h"
#include "Blueprint/WidgetBlueprintLibrary.h"

int32 UGridLinesWidget::NativePaint(
    const FPaintArgs&          Args,
    const FGeometry&           AllottedGeometry,
    const FSlateRect&          MyCullingRect,
    FSlateWindowElementList&   OutDrawingElements,
    int32                      LayerId,
    const FWidgetStyle&        InWidgetStyle,
    bool                       bParentEnabled
) const
{
    // 1) Build the paint context on the incoming layer
    FPaintContext Context(
        AllottedGeometry,
        MyCullingRect,
        OutDrawingElements,
        LayerId,
        InWidgetStyle,
        bParentEnabled
    );

    const FVector2D Origin(0, 0);
    const float GridWidth  = Columns * TileSize;
    const float GridHeight = Rows    * TileSize;

    // 2) Interior grid lines (skip r==0, r==Rows and c==0, c==Columns)
    for (int32 r = 1; r < Rows; ++r)
    {
        float Y = r * TileSize;
        UWidgetBlueprintLibrary::DrawLine(
            Context,
            Origin + FVector2D(0, Y),
            Origin + FVector2D(GridWidth, Y),
            LineColor,
            false,
            LineThickness
        );
    }
    for (int32 c = 1; c < Columns; ++c)
    {
        float X = c * TileSize;
        UWidgetBlueprintLibrary::DrawLine(
            Context,
            Origin + FVector2D(X, 0),
            Origin + FVector2D(X, GridHeight),
            LineColor,
            false,
            LineThickness
        );
    }

    // 3) Outer outline: four DrawBox strips (bleed by OutlineExtension)
    const float T = OutlineThickness;
    const float E = OutlineExtension;
    const FVector2D GridSize(GridWidth, GridHeight);
    USlateBrushAsset* Brush = BorderBrushAsset;
    const FLinearColor Tint = EdgeColor;

    // TOP (extends up by E, out left/right by E)
    UWidgetBlueprintLibrary::DrawBox(
        Context,
        FVector2D(-E,    -E),
        FVector2D(GridSize.X + 2*E, T + E),
        Brush,
        Tint
    );

    // BOTTOM (extends down by E, out left/right by E)
    UWidgetBlueprintLibrary::DrawBox(
        Context,
        FVector2D(-E,    GridSize.Y - T),
        FVector2D(GridSize.X + 2*E, T + E),
        Brush,
        Tint
    );

    // LEFT (extends left by E, up/down by E)
    UWidgetBlueprintLibrary::DrawBox(
        Context,
        FVector2D(-E,    -E),
        FVector2D(T + E, GridSize.Y + 2*E),
        Brush,
        Tint
    );

    // RIGHT (extends right by E, up/down by E)
    UWidgetBlueprintLibrary::DrawBox(
        Context,
        FVector2D(GridSize.X - T, -E),
        FVector2D(T + E,      GridSize.Y + 2*E),
        Brush,
        Tint
    );

    // 4) Paint any children on top
    return Super::NativePaint(
        Args, AllottedGeometry, MyCullingRect,
        OutDrawingElements, LayerId + 1,
        InWidgetStyle, bParentEnabled
    );
}
