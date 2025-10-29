// GridCellWidget.h
#pragma once
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"
#include "GridCellWidget.generated.h"

// Delegate to tell the painter which index was clicked
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCellClicked, int32, Index);

UCLASS()
class UGridCellWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	// Bound via UMG Designer: your Button inside the widget
	UPROPERTY(meta=(BindWidget))
	UButton* CellButton;

	// Fired when the user clicks this cell
	UPROPERTY(BlueprintAssignable)
	FOnCellClicked OnCellClicked;

	// Set this cell’s index and on/off state, refresh color
	UFUNCTION(BlueprintCallable)
	void InitCell(int32 InIndex, bool bOn)
	{
		Index = InIndex;
		bCellOn = bOn;
		if (CellButton)
		{
			CellButton->WidgetStyle.Normal.TintColor = bOn ? FSlateColor(FLinearColor::Green) : FSlateColor(FLinearColor::Gray);
		}
	}

protected:
	virtual void NativeConstruct() override
	{
		Super::NativeConstruct();
		if (CellButton)
		{
			CellButton->OnClicked.AddDynamic(this, &UGridCellWidget::HandleClicked);
		}
	}

private:
	UFUNCTION()
	void HandleClicked()
	{
		OnCellClicked.Broadcast(Index);
	}

	// stored between InitCell and click
	int32 Index = 0;
	bool  bCellOn = false;
};
