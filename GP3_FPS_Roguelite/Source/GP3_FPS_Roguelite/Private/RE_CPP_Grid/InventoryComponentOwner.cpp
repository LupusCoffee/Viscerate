// Fill out your copyright notice in the Description page of Project Settings.

#include "RE_CPP_Grid/InventoryComponentOwner.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/PlayerController.h"
#include "RE_CPP_Grid/HUD/InventoryGridWidget.h"

UInventoryOwnerComponent::UInventoryOwnerComponent()
{
    PrimaryComponentTick.bCanEverTick = false;

    // Create inventory component as subobject if not set externally
 //    InventoryComponent = CreateDefaultSubobject<UInventoryComponent>(TEXT("InventoryComponent"));
	// GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, TEXT("Successfully Attached Inventory Component to the Player!"));
}

void UInventoryOwnerComponent::BeginPlay()
{
    Super::BeginPlay();

    // Ensure the inventory component reference is valid
    if (!InventoryComponent)
    {
        InventoryComponent = GetOwner()->FindComponentByClass<UInventoryComponent>();
    }
}

void UInventoryOwnerComponent::OpenInventory()
{
    APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
    if (!PC) return;

    UGameplayStatics::SetGamePaused(GetWorld(), true);

    if (!FixInventoryWidget(PC)) return;
    
    InventoryWidget->AddToViewport();
    InventoryWidget->SetVisibility(ESlateVisibility::Visible);

    PC->SetShowMouseCursor(true);

    
    FInputModeGameAndUI InputMode;
        
    InputMode.SetWidgetToFocus(InventoryWidget->TakeWidget());
    InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
    PC->SetInputMode(InputMode);

    InventoryWidget->ClearGrids();
    InventoryWidget->AddInventoryGrid(GetInventoryComponent());

    // Refresh the display when showing
    RefreshInventoryDisplay_Implementation();
}

void UInventoryOwnerComponent::CloseInventory()
{
    APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
    if (!PC) return;

    UGameplayStatics::SetGamePaused(GetWorld(), false);

    if (!FixInventoryWidget(PC)) return;
    
    InventoryWidget->SetVisibility(ESlateVisibility::Hidden);
    InventoryWidget->RemoveFromViewport();

    PC->SetShowMouseCursor(false);
    PC->SetInputMode(FInputModeGameOnly());
}

bool UInventoryOwnerComponent::FixInventoryWidget(APlayerController* PC)
{
    if (!PC) return false;
    
    if (!InventoryWidget && InventoryWidgetClass)
    {
        InventoryWidget = Cast<UInventoryWidget>(CreateWidget(PC, InventoryWidgetClass));
        if (!InventoryWidget)
            return false;
    }

    return true;
}


UInventoryComponent* UInventoryOwnerComponent::GetInventoryComponent_Implementation()
{
    return InventoryComponent;
}

bool UInventoryOwnerComponent::CanInteractWithInventory_Implementation(AActor* Interactor)
{
    // By default, allow interaction
    return true;
}

TSubclassOf<UUserWidget> UInventoryOwnerComponent::GetItemWidgetClass_Implementation()
{
    return ItemWidgetClass;
}

void UInventoryOwnerComponent::ToggleInventoryVisibility_Implementation()
{
    APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
    if (!PC) return;

    if (!InventoryWidget && InventoryWidgetClass)
    {
        InventoryWidget = Cast<UInventoryWidget>(CreateWidget(PC, InventoryWidgetClass));
        if (!InventoryWidget)
            return;
    }

    if (InventoryWidget->IsInViewport())
    {
        CloseInventory();
        InventoryWidget->OnInventoryClosed();
    }
    else
    {
        OpenInventory();
        InventoryWidget->OnInventoryOpened();
    }
}

void UInventoryOwnerComponent::RefreshInventoryDisplay_Implementation()
{
    // Refresh inventory grid widget if available
    if (InventoryComponent && InventoryComponent->InventoryGridWidgetReference)
    {
        InventoryComponent->InventoryGridWidgetReference->Refresh();
    }
}

TSubclassOf<UUserWidget> UInventoryOwnerComponent::GetInventoryGridWidgetClass_Implementation()
{
    return InventoryGridWidgetClass;
}

UInventoryComponent* UInventoryOwnerComponent::GetInventoryComponent() const
{
    return InventoryComponent;
}

float UInventoryOwnerComponent::GetTileSize() const
{
    if (InventoryComponent)
    {
        return InventoryComponent->TileSize;
    }
    return 40.0f; // Default fallback value
}

void UInventoryOwnerComponent::OnItemDragStarted(UModule* Item)
{
    if (InventoryComponent && Item)
    {
        InventoryComponent->RemoveItem(Item);
        RefreshInventoryDisplay_Implementation();
        
        if (ARoguelikeGameState* RState = Cast<ARoguelikeGameState>(GetWorld()->GetGameState()))
        {
            RState->GetDelegateData()->GetOnSelectedItemDelegate()->Broadcast();
        }
    }
}
