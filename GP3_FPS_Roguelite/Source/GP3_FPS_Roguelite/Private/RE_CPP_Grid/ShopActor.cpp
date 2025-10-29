// ShopActor.cpp
#include "RE_CPP_Grid/ShopActor.h"

#include "Blueprint/UserWidget.h"
#include "RE_CPP_Grid/HUD/InventoryWidget.h"
#include "RE_CPP_Grid/HUD/InventoryGridWidget.h"
#include "RE_CPP_Grid/HUD/ItemWidget.h"

AShopActor::AShopActor()
{
    PrimaryActorTick.bCanEverTick = false;

    ShopInventoryOwner = CreateDefaultSubobject<UInventoryOwnerComponent>(TEXT("InventoryOwnerComponent"));
    ShopInventoryOwner->SetIsReplicated(false);
}

void AShopActor::BeginPlay()
{
    Super::BeginPlay();
    
    InventoryComponent = ShopInventoryOwner->GetInventoryComponent();
    
    if (InventoryComponent)
    {
        InventoryComponent->Columns = 5;
        InventoryComponent->Rows = 4;
        InventoryComponent->TileSize = 64.0f;
        InventoryComponent->Items.SetNum(InventoryComponent->Columns * InventoryComponent->Rows);
    }
}

// IInventoryInterface
UInventoryComponent* AShopActor::GetInventoryComponent_Implementation()
{
    return ShopInventoryOwner->GetInventoryComponent();
}

bool AShopActor::CanInteractWithInventory_Implementation(AActor* Interactor)
{
    return true;
}

TSubclassOf<UUserWidget> AShopActor::GetItemWidgetClass_Implementation()
{
    return ItemWidgetClass;
}

TSubclassOf<UUserWidget> AShopActor::GetInventoryGridWidgetClass_Implementation()
{
    return InventoryGridWidgetClass;
}

void AShopActor::ToggleInventoryVisibility_Implementation()
{
    if (!SpawnedInventoryWidget && InventoryWidgetClass)
    {
        SpawnedInventoryWidget = CreateWidget<UUserWidget>(GetWorld(), InventoryWidgetClass);
        SpawnedInventoryWidget->AddToViewport();
        SpawnedInventoryWidget->SetVisibility(ESlateVisibility::Hidden);
    }

    if (SpawnedInventoryWidget)
    {
        const bool bVisible = SpawnedInventoryWidget->IsVisible();
        SpawnedInventoryWidget->SetVisibility(bVisible ? ESlateVisibility::Hidden : ESlateVisibility::Visible);

        if (!bVisible)
        {
            // When shown, populate the grids
            if (UInventoryWidget* InvW = Cast<UInventoryWidget>(SpawnedInventoryWidget))
            {
                InvW->ClearGrids();
                InvW->AddInventoryGrid(ShopInventoryOwner->GetInventoryComponent(), 0.5f);
            }
        }
    }
}

void AShopActor::RefreshInventoryDisplay_Implementation()
{
    if (SpawnedInventoryWidget)
    {
        if (UInventoryWidget* InvW = Cast<UInventoryWidget>(SpawnedInventoryWidget))
        {
            InvW->ClearGrids();
            InvW->AddInventoryGrid(ShopInventoryOwner->GetInventoryComponent(), 0.5f);
        }
    }
}
