// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InventoryDataStructs.generated.h"

USTRUCT()
struct FLineSegment
{
	GENERATED_USTRUCT_BODY();

	FLineSegment()
	{
		Start = FVector2D(0.0f, 0.0f);
		End = FVector2D(0.0f, 0.0f);
	}

	FLineSegment(const FVector2D& InStart, const FVector2D& InEnd)
		: Start(InStart), End(InEnd)
	{
	}

	FVector2D Start;
	FVector2D End;
};

USTRUCT()
struct FLines
{
	GENERATED_USTRUCT_BODY();

	FLines()
	{

	}

	TArray<FLineSegment> XLines;
	TArray<FLineSegment> YLines;
};

USTRUCT()
struct FMousePositionInTile
{
	GENERATED_USTRUCT_BODY();

	FMousePositionInTile()
	{

	};

	bool Right;
	bool Down;
};

class GP3_FPS_ROGUELITE_API InventoryDataStructs
{
public:

};
