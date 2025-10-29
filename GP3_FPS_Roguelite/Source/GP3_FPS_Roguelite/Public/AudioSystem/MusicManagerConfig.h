// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "MusicManagerConfig.generated.h"

class UAkAudioEvent;

UCLASS(BlueprintType, Blueprintable)
class GP3_FPS_ROGUELITE_API UMusicManagerConfig : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category = "Maps") FString MenuMapName;
	UPROPERTY(EditAnywhere, Category = "Maps") TAssetSubclassOf<ULevel> MenuMap;

	UPROPERTY(EditAnywhere, Category="Events") UAkAudioEvent* OnDeathEvent;
	UPROPERTY(EditAnywhere, Category="Events") UAkAudioEvent* OnRevivalEvent;
	
	UPROPERTY(EditAnywhere, Category="Events") UAkAudioEvent* StartMenuSwitch;
	UPROPERTY(EditAnywhere, Category="Events") UAkAudioEvent* StopMenuSwitch;
	UPROPERTY(EditAnywhere, Category="Events") UAkAudioEvent* StartGameplaySwitch;
	UPROPERTY(EditAnywhere, Category="Events") UAkAudioEvent* StopGameplaySwitch;
};
