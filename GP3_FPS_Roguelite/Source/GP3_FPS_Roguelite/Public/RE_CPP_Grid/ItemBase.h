// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Actor.h"
#include "StatModifierSystem/Module.h"
#include "ItemBase.generated.h"

class URogueliteGameInstance;

UCLASS()
class GP3_FPS_ROGUELITE_API AItemBase : public AActor
{
	GENERATED_BODY()

public:
	AItemBase();

	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USphereComponent* Sphere;
	
	FIntPoint GetDimensions() const;

	UTexture2D* GetIcon() const;

	bool GetIsRotated();

	void RotateItem();

	UFUNCTION(BlueprintCallable)
	FString GetModuleName();

	UFUNCTION(BlueprintCallable)
	FString GetModuleDescription();

	UFUNCTION(BlueprintCallable)
	FIntPoint GetModuleDimensions();

	UFUNCTION(BlueprintCallable)
	UModule* GetModule();

	UFUNCTION(BlueprintCallable)
	void SetModule(UModule* InModule);

protected:
	virtual void BeginPlay() override;

	//UPROPERTY(EditAnywhere, BlueprintReadWrite)
	//TSubclassOf<UModule> Module;

	virtual void GetRandomModule();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Item Info")
	FIntPoint Dimensions;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Item Info")
	UTexture2D* Icon;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item Info", meta = (AllowPrivateAccess = true))
	bool IsConsumable;
	
	UPROPERTY(VisibleAnywhere, Category="Item Info")
	bool isRotated;

	UPROPERTY()
	URogueliteGameInstance* Instance;

	UFUNCTION(BlueprintImplementableEvent)
	void PingInteractPrompt();

	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* FloatingMesh;

	float ElapsedTime = 0.0f;

	// What will actually be accessed.
	UPROPERTY(VisibleAnywhere, Category="Item")
	UModule* ModuleData;
};
