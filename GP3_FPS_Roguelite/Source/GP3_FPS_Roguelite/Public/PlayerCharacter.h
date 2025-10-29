// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/HealthComponent.h"
#include "Components/VFXManagerComponent.h"
#include "GameFramework/Character.h"
#include "RE_CPP_Grid/InventoryComponent.h"
#include "StateMachines/PlayerStateMachine.h"
#include "StatModifierSystem/StatHandlerComponent.h"
#include "PlayerCharacter.generated.h"

class UInventoryOwnerComponent;
class UInventoryWidget;
class UCameraComponent;
class UGunComponent;
class APlayerHUD;
class AMainCharacterController;
class ARoguelikeGameState;
class UUserWidget;

UCLASS()
class GP3_FPS_ROGUELITE_API APlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	APlayerCharacter();
	virtual void Tick(float DeltaTime) override;
	UPlayerStateMachine* GetPlayerStateMachine() const;
	UGunComponent* GetGunComponent();
	UCameraComponent* GetCameraComponent();
	UCharacterMovementComponent* GetCharacterMovementComponent();
	UInventoryComponent* GetInventoryComponent();
	UStatHandlerComponent* GetStatHandlerComponent();
	UFUNCTION(BlueprintCallable, BlueprintPure) ARoguelikeGameState* GetGameState();
	
	float GetMoveSpeed() const;
	float GetCurrentMoveSpeed() const;
	float GetMeleeDamage() const;
	float GetMeleeSpeed() const;
	float GetMeleeDamageMultiplierBelow50PercentHP() const;
	float GetMeleeStunDamageMultiplier() const;
	float GetMeleeHitBoxRadius() const;
	float GetMeleeHitBoxCastDistance() const;
	USceneComponent* GetMeleeHitStartLocationSceneComponent() const;
	USkeletalMeshComponent* GetMeleeLegSkeletalMeshComponent() const;
	USkeletalMeshComponent* GetCharacterStaticMeshComponent() const;
	USkeletalMeshComponent* GetGunSkeletalMeshComponent() const;

	//sry
	void SetCurrentMoveSpeed(float Value);
	void SetMeleeDamage(float Value);
	void SetMeleeSpeed(float Value);
	void SetMeleeDamageMultiplierBelow50PercentHP(float Value);
	
	void ToggleCanKick(bool CanKick);
	void IncreaseMoveSpeed(float Multiplier);
	void ResetMoveSpeed();
	void OnMoveInputStarted();
	void OnMoveInputFinished();
	void OnKickInput();
	void OnJumpInput();
	void MovePlayer();


	UFUNCTION(BlueprintCallable)
	FVector GetCharacterMovementVector();

	TArray<FItemPosition> GetInventoryBackup();
	UPROPERTY(BlueprintReadWrite, Category = "Player Dash Info")
	bool b_CanDash;

	void OnDash();
	
	// public so that it can be called when upgrading too.
	UFUNCTION(BlueprintCallable)
	void ApplyUpgradesToStats();

	float GetCurrentHealth();
	void SetCurrentHealth(float Value);
	void MaximiseHealth();

	UFUNCTION(BlueprintCallable)
	UPlayerStateMachine* GetPlayerStateMachine();

	UFUNCTION(BlueprintImplementableEvent)
	void OnDashStarted();
	UFUNCTION(BlueprintImplementableEvent)
	void OnDashFinished();
protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Move Speed")
	float m_MoveSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Move Speed")
	float m_Acceleration;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Move Speed")
	float m_DashDistance;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Move Speed")
	float m_DashCooldownTime;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Melee")
	float m_MeleeDamage;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Melee")
	float m_MeleeSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Melee")
	float m_MeleeStunDamageMultiplier;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Melee")
	float m_MeleeHitBoxRadius;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Melee")
	float m_MeleeHitBoxCastDistance;

	//sorry again
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Melee")
	float MeleeAttackDamageMultiplierBelow50PercentHP = 1;

	
	UPROPERTY()
	TObjectPtr<UPlayerStateMachine> m_PlayerStateMachine;
	UPROPERTY()
	TObjectPtr<APlayerHUD> m_PlayerHUD;
	UPROPERTY()
	TObjectPtr<UGunComponent> m_GunComponent;
	UPROPERTY()
	TObjectPtr<UHealthComponent> m_HealthComponent;
	UPROPERTY()
	TObjectPtr<UCharacterMovementComponent> m_CharacterMovement;
	UPROPERTY()
	TObjectPtr<UCameraComponent> m_CameraComponent;
	UPROPERTY()
	TObjectPtr<ARoguelikeGameState> m_GameState;

	/** Holds the UInventoryComponent and exposes the IInventoryInterface */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CPP Spatial Inventory")
	UInventoryOwnerComponent* InventoryOwnerComponent;

	/** The UMG widget blueprint class for the entire inventory UI */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CPP Spatial Inventory")
	TSubclassOf<UUserWidget> InventoryWidgetClass;

	/** Runtime instance of the inventory widget */
	UPROPERTY(BlueprintReadOnly)
	UInventoryWidget* InventoryWidget;

	UFUNCTION(BlueprintCallable)
	void OpenPlayerAndChestInventory(UInventoryComponent* OtherInv);

	UFUNCTION(BlueprintCallable)
	void ToggleInventory();

	UFUNCTION()
	void OnPlayerDied();

private:
	UPROPERTY()
	TObjectPtr<USkeletalMeshComponent> m_GunSkeletalMeshComponent;
	UPROPERTY()
	TObjectPtr<USkeletalMeshComponent> m_CharacterMeshComponent;
	UPROPERTY()
	TObjectPtr<AMainCharacterController> m_PlayerController;
	UPROPERTY()
	TObjectPtr<USkeletalMeshComponent> m_MeleeLegSkeletalMeshComponent;
	UPROPERTY()
	TObjectPtr<USceneComponent> m_MeleeHitStartLocationSceneComponent;
	UPROPERTY()
	TObjectPtr<UInventoryComponent> m_InventoryComponent;
	UPROPERTY()
	TObjectPtr<UStatHandlerComponent> m_StatHandlerComponent;
	UPROPERTY()
	TObjectPtr<UVFXManagerComponent> m_VFXManager;

	bool m_CanKick = true;
	float m_CurrentMoveSpeed;
	FVector m_CharacterMovementVector;
	FVector m_MovementVector;
	const FName m_GunMeshTag = "Gun";
	const FName m_MeleeLegSkeletalMeshTag = "Melee Leg";
	const FName m_CharacterMeshTag = "Character";
	bool m_IsFallingLastTick = false;
	bool m_IsFallingThisTick = false;

	void CheckForDeath();
	void CheckForAirTime();
	void SubscribeToEvents();
	void UnsubscribeFromEvents();
	void SetupInventory();

	void StopDashVelocity(); // just a lil helper function
	void ResetDash();

	FTimerHandle DashDurationTimerHandle;
	FTimerHandle DashCooldownTimerHandle;
	FTimerHandle StopDashTimerHandle;

	// Buncha values that will be used.
	float ScaledMaxHealth;
	float DefaultMoveSpeed;
	float ScaledAcceleration;
	float ScaledDashDistance;
	float ScaledDashCooldownTime;
	float ScaledMeleeDamage;
	float ScaledMeleeSpeed;
	float ScaledMeleeCooldownTime;


	bool bIsDashing;
	float  ElapsedDashTime = 0.f;
	float  DefaultFOV      = 90.f;
	float  DashFOV         = 100.f;

	float RampUpTime = 0.05f;
	float PeakHoldTime = 0.05f;
	float RampDownTime = 0.1f;
	
	int32 FOVPhase = 0;
	float FOVPhaseElapsed = 0.f;
};
