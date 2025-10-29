#pragma once

#include "CoreMinimal.h"
#include "AkAudioEvent.h"
#include "Core/RoguelikeGameState.h"
#include "AudioSystem/MusicManagerConfig.h"
#include "UObject/Object.h"
#include "MusicManager.generated.h"

class UMusicManagerConfig;
class URogueliteGameInstance;
class UAkAudioEvent;
class FAkAudioDevice;

UCLASS()
class GP3_FPS_ROGUELITE_API UMusicManager : public UObject
{
	GENERATED_BODY()

public:
	void Init(URogueliteGameInstance* GameInstance);
	void Deinit();

	UFUNCTION(BlueprintCallable) void StartMusicOnLoadMap(UWorld* LoadedWorld);
	UFUNCTION(BlueprintCallable) void StopMusicOnUnloadMap(FString NextWorld);
	void PostMusicEventGlobally(UAkAudioEvent* AkEvent);

protected:
	UPROPERTY() URogueliteGameInstance* m_GameInstance = nullptr;
	UPROPERTY() UMusicManagerConfig* m_MusicManagerConfig = nullptr;
	
	bool bMenuMusicPlaying = false;
	bool bGameplayMusicPlaying = false;
};
