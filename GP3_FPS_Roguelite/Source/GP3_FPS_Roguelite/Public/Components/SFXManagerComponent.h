// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Enums/SFXType.h"
#include "SFXManagerComponent.generated.h"


class UAkAudioEvent;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent), Blueprintable)
class GP3_FPS_ROGUELITE_API USFXManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	USFXManagerComponent();
	
	UFUNCTION(BlueprintCallable)
	TMap<TEnumAsByte<ESFXType>, UAkAudioEvent*>& GetDefaultSFXData();
	UFUNCTION(BlueprintCallable)
	TMap<TEnumAsByte<ESFXType>, UAkAudioEvent*>& GetCurrentSFXData();
	

protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "SFX Data for the Actor")
	TMap<TEnumAsByte<ESFXType>, UAkAudioEvent*> m_DefaultSFXData;
	UPROPERTY(BlueprintReadOnly, Category = "VFX Data for the Actor")
	TMap<TEnumAsByte<ESFXType>, UAkAudioEvent*> m_CurrentSFXData;
};
