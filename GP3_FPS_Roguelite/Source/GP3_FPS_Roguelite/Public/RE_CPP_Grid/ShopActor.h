// ShopActor.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InventoryComponentOwner.h"
#include "InventoryInterface.h"
#include "ShopActor.generated.h"

UCLASS()
class GP3_FPS_ROGUELITE_API AShopActor : public AActor, public IInventoryInterface
{
	GENERATED_BODY()

public:
	AShopActor();

	/** IInventoryInterface implementation **/
	virtual UInventoryComponent* GetInventoryComponent_Implementation() override;
	virtual bool CanInteractWithInventory_Implementation(AActor* Interactor) override;
	virtual TSubclassOf<UUserWidget> GetItemWidgetClass_Implementation() override;
	virtual TSubclassOf<UUserWidget> GetInventoryGridWidgetClass_Implementation() override;
	virtual void ToggleInventoryVisibility_Implementation() override;
	virtual void RefreshInventoryDisplay_Implementation() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UInventoryComponent* InventoryComponent = nullptr;

protected:
	virtual void BeginPlay() override;

	/** Inventory owner component holding the shop's inventory */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory")
	UInventoryOwnerComponent* ShopInventoryOwner;

	/** Widget classes to use (set in Blueprint or defaults) */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Inventory|UI")
	TSubclassOf<UUserWidget> InventoryWidgetClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Inventory|UI")
	TSubclassOf<UUserWidget> InventoryGridWidgetClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Inventory|UI")
	TSubclassOf<UUserWidget> ItemWidgetClass;

	/** Runtime widget instance */
	UPROPERTY()
	UUserWidget* SpawnedInventoryWidget;
};