// Fill out your copyright notice in the Description page of Project Settings.


#include "RE_CPP_Grid/HUD/InventoryWidget.h"

#include "RE_CPP_Grid/InventoryComponentOwner.h"
#include "RE_CPP_Grid/ItemBase.h"
#include "Blueprint/DragDropOperation.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/TextBlock.h"
#include "RE_CPP_Grid/HUD/InventoryGridWidget.h"
#include "Worldgen/DungeonManager.h"

void UInventoryWidget::NativeConstruct()
{
	Super::NativeConstruct();

	// Get owning pawn generically
	OwningPawn = Cast<APawn>(GetOwningPlayerPawn());
	if (OwningPawn)
	{
		// Try to get interface from pawn first
		InventoryInterface = Cast<IInventoryInterface>(OwningPawn);

		// If not on pawn, check for component implementing the interface
		if (!InventoryInterface)
		{
			UActorComponent* Component = OwningPawn->GetComponentByClass(UInventoryOwnerComponent::StaticClass());
			InventoryInterface = Cast<IInventoryInterface>(Component);
		}
	}
}

FReply UInventoryWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	return FReply::Handled();
}

bool UInventoryWidget::NativeOnDrop(
	const FGeometry& InGeometry,
	const FDragDropEvent& InDragDropEvent,
	UDragDropOperation* InOperation)
{
	if (!InOperation || !InOperation->Payload)
		return false;

	// If dropped is invalid, just dont drop it.
	UModule* Dropped = Cast<UModule>(InOperation->Payload);
	if (!Dropped)
		return false;
	
	if (CurrentGridWidget)
	{
		// This is for consuming the module.

		UGunManagerSubSystem* GunManager = GetWorld() ? GetWorld()->GetGameInstance()->GetSubsystem<UGunManagerSubSystem>() : nullptr;

		if (GunManager && GunManager->PlayerWeaponReachedMaxLevel())
		{ 
			return DropItem(Dropped);
		}
		
		FVector2D ScreenPos = InDragDropEvent.GetScreenSpacePosition();
		FGeometry Geo = ConsumeText->GetCachedGeometry();
		FVector2D Local = Geo.AbsoluteToLocal(ScreenPos);
		FVector2D Size  = Geo.GetLocalSize();

		if (Local.X >= 0 && Local.Y >= 0 &&
			Local.X <= Size.X && Local.Y <= Size.Y)
		{
			CurrentGridWidget->ConsumeModule(Dropped);
			return true;
		}
	}
	
	// Normal drop on ground stuff.
	return DropItem(Dropped);
}


bool UInventoryWidget::DropItem(UModule* OriginalItem)
{
	if (!OriginalItem) return false;

    if (ARoguelikeGameState* RState = Cast<ARoguelikeGameState>(GetWorld()->GetGameState()))
    {
	    RState->GetDelegateData()->GetOnDeselectedItemDelegate()->Broadcast();
    }
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("THERE IS NO ROGUELITE GAME STATE"));
	}

	OriginalItem->DectivateModule();
	
	// ✅ Remove from persistent list
	URogueliteGameInstance* Instance = Cast<URogueliteGameInstance>(GetWorld()->GetGameInstance());
	if (Instance)
	{
		UDungeonManager* DM = Instance->GetSubsystem<UDungeonManager>();
		if (DM)
		{
			DM->PlayerEquippedModules.Remove(OriginalItem);
		}
	}

	FVector SpawnLocation = OwningPawn->GetActorLocation();
	FRotator SpawnRotation = OwningPawn->GetActorRotation();
	SpawnLocation.Z -= 85.0f;

	FActorSpawnParameters SpawnParameters;
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	if (!Instance) return false;

	SpawnedItem = GetWorld()->SpawnActor<AItemBase>(Instance->PhysicalItem, SpawnLocation, SpawnRotation, SpawnParameters);
	if (SpawnedItem)
	{
		SpawnedItem->SetModule(OriginalItem);
		UE_LOG(LogTemp, Log, TEXT("SUCCESFULLY DROPPED ITEM ON THE FLOOR"));
	}
	else
	{
		UE_LOG(LogTemp, Log, TEXT("FAILED TO DROP ITEM ON THE FLOOR"));
	}
	return true;
}


UInventoryGridWidget* UInventoryWidget::AddInventoryGrid(UInventoryComponent* InventoryComponent, float SizeRatio)
{
    if (!InventoryComponent || !HorizontalBox)
        return nullptr;
	
    TSubclassOf<UUserWidget> GridWidgetClass = nullptr;
    if (InventoryInterface)
    {
        GridWidgetClass = InventoryInterface->Execute_GetInventoryGridWidgetClass(
            InventoryInterface->_getUObject());
    }

    if (!GridWidgetClass)
        return nullptr;

    // Spawn in new grid
    UInventoryGridWidget* GridWidget = CreateWidget<UInventoryGridWidget>(this, GridWidgetClass);
    if (!GridWidget)
        return nullptr;
	
    GridWidgets.Add(GridWidget);
	CurrentGridWidget = GridWidget;

	
    // Add to horizontal box
    if (UHorizontalBoxSlot* BoxSlot = HorizontalBox->AddChildToHorizontalBox(GridWidget))
    {
        if (GridWidgets.Num() == 1)
        {
            UCanvasPanelSlot* HBoxSlot = Cast<UCanvasPanelSlot>(HorizontalBox->Slot);
            if (HBoxSlot)
            {
                HBoxSlot->SetAnchors(FAnchors(0.5f, 0.5f, 0.5f, 0.5f));
                HBoxSlot->SetAlignment(FVector2D(0.5f, 0.5f));
                HBoxSlot->SetPosition(FVector2D(0, 0));
                HBoxSlot->SetAutoSize(true);
            }
        }
        else
        {
            BoxSlot->SetHorizontalAlignment(HAlign_Fill);
            BoxSlot->SetVerticalAlignment(VAlign_Fill);
        }

        // Set the size ratio (percentage of width)
        BoxSlot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
        BoxSlot->SetPadding(FMargin(5.0f));

        // Adjusting if there are multiple grids.
        if (GridWidgets.Num() > 1)
        {
            for (int32 i = 0; i < HorizontalBox->GetChildrenCount(); i++)
            {
                if (UHorizontalBoxSlot* ChildSlot = Cast<UHorizontalBoxSlot>(HorizontalBox->GetSlots()[i]))
                {
                    FSlateChildSize Size(ESlateSizeRule::Fill);
                    Size.Value = 1.0f / GridWidgets.Num();
                    ChildSlot->SetSize(Size);
                }
            }
        }
    }

    // Set the inventory widget reference in the grid
    GridWidget->SetInventoryWidget(this);

    UE_LOG(LogTemp, Warning, TEXT("Adding Inventory Grid: %s"), *GetNameSafe(GridWidget));

    return GridWidget;
}

void UInventoryWidget::ClearGrids()
{
	GridWidgets.Empty();
	HorizontalBox->ClearChildren();
}
