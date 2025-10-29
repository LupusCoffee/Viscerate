// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InventoryComponent.h"
#include "InventoryInterface.h"
#include "ItemDataProvider.h"
#include "HUD/InventoryWidget.h"
#include "UObject/Object.h"
#include "InventoryComponentOwner.generated.h"

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class GP3_FPS_ROGUELITE_API UInventoryOwnerComponent : public UActorComponent,
                                                       public IInventoryInterface,
													   public IItemDataProvider
{
	GENERATED_BODY()

public:
	UInventoryOwnerComponent();

	// InventoryInterface implementations
	virtual UInventoryComponent* GetInventoryComponent_Implementation() override;
	virtual bool CanInteractWithInventory_Implementation(AActor* Interactor) override;
	virtual TSubclassOf<UUserWidget> GetItemWidgetClass_Implementation() override;
	virtual void ToggleInventoryVisibility_Implementation() override;
	virtual void RefreshInventoryDisplay_Implementation() override;
	virtual TSubclassOf<UUserWidget> GetInventoryGridWidgetClass_Implementation() override;

	// ItemDataProvider implementations
	virtual UInventoryComponent* GetInventoryComponent() const override;
	virtual float GetTileSize() const override;
	virtual void OnItemDragStarted(UModule* Item) override;

	// Properties
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Inventory")
	UInventoryComponent* InventoryComponent;

	// Item Widget
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="UI")
	TSubclassOf<UUserWidget> ItemWidgetClass;

	// Inventory Widget
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="UI")
	TSubclassOf<UUserWidget> InventoryWidgetClass;

	// Inventory Grid Widget
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="UI")
	TSubclassOf<UUserWidget> InventoryGridWidgetClass;

	UPROPERTY()
	UInventoryWidget* InventoryWidget;

protected:
	virtual void BeginPlay() override;

	void OpenInventory();
	void CloseInventory();
	bool FixInventoryWidget(APlayerController* PC);
};
