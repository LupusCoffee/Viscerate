#pragma once

#include "CoreMinimal.h"
#include "Camera/CameraComponent.h"
#include "Enums/FiringMode.h"
#include "GameFramework/PlayerController.h"
#include "GP3_FPS_Roguelite/Public/PlayerCharacter.h"
#include "StatModifierSystem/StatModifier.h"
#include "MainCharacterController.generated.h"

class UStatModifier;
class UGunComponent;

UCLASS()
class GP3_FPS_ROGUELITE_API AMainCharacterController : public APlayerController
{
	GENERATED_BODY()

public:
	AMainCharacterController();
	
	UFUNCTION(BlueprintCallable)
	FVector2D GetControllerMovementVector();
	
protected:
	virtual void OnPossess(APawn* InPawn) override;
	UFUNCTION(BlueprintCallable)
	void OnMoveInputStarted(FVector2D MovementInput);
	UFUNCTION(BlueprintCallable)
	void OnMoveInputFinished();
	UFUNCTION(BlueprintCallable)
	void RotateCharacter(FVector2D LookInput);
	UFUNCTION(BlueprintCallable)
	void OnFireInput();
	UFUNCTION(BlueprintCallable)
	void OnAlternateFireInput();
	UFUNCTION(BlueprintCallable)
	void OnReloadInput();
	UFUNCTION(BlueprintCallable)
	void OnJumpInput();
	UFUNCTION(BlueprintCallable)
	void OnKickInput();

	UFUNCTION(BlueprintCallable)
	void OnDashInput();

	UPROPERTY(EditDefaultsOnly, Category = "Hitscan")
	float m_TraceDistance;
	TObjectPtr<UCameraComponent> m_CameraComponent;

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<APlayerCharacter> m_ControlledPlayer;

	UPROPERTY(EditDefaultsOnly, Category = "Projectile")
	TSubclassOf<AActor> m_Projectile;

	UPROPERTY(EditDefaultsOnly, Category = "Projectile")
	TSubclassOf<UStatModifier> ModifierSetOnHit; //smh

private:
	UPROPERTY()
	TObjectPtr<ARoguelikeGameState> m_GameState;
	UPROPERTY()
	TObjectPtr<UGunComponent> m_PlayerGun;
	UPROPERTY()
	TObjectPtr<APlayerHUD> m_PlayerHUD;
	
	FVector2D m_MovementVector;
	FCollisionObjectQueryParams m_ObjectsIncluded;
	FCollisionQueryParams m_QueryParams;

	void StartHitScan(EFiringMode FiringMode);
};


