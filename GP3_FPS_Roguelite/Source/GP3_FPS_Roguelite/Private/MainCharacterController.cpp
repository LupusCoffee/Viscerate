#include "MainCharacterController.h"
#include "States/PlayerIdleState.h"
#include "States/PlayerJumpingState.h"
#include "States/PlayerRunningState.h"
#include "PlayerHUD.h"
#include "Components/GunComponent.h"
#include "States/PlayerStateBase.h"


AMainCharacterController::AMainCharacterController()
{
	PrimaryActorTick.bCanEverTick = true;
}

FVector2D AMainCharacterController::GetControllerMovementVector()
{
	return m_MovementVector;
}

void AMainCharacterController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	m_ControlledPlayer = Cast<APlayerCharacter>(InPawn);
	m_ControlledPlayer->bUseControllerRotationPitch = true;
	m_PlayerGun = m_ControlledPlayer->GetGunComponent();
	m_PlayerHUD = Cast<APlayerHUD>(GetHUD());
	m_GameState = Cast<ARoguelikeGameState>(GetWorld()->GetGameState());
	m_CameraComponent = m_ControlledPlayer->GetComponentByClass<UCameraComponent>();
	m_CameraComponent->bUsePawnControlRotation = true;
}

void AMainCharacterController::OnMoveInputStarted(FVector2D MovementInput)
{
	if (m_ControlledPlayer != nullptr)
	{
		m_MovementVector = MovementInput;
		m_ControlledPlayer->OnMoveInputStarted();
	}
}

void AMainCharacterController::OnMoveInputFinished()
{
	if (m_ControlledPlayer != nullptr)
	{
		m_MovementVector = FVector2D::ZeroVector;
		m_ControlledPlayer->OnMoveInputFinished();
	}
}

void AMainCharacterController::RotateCharacter(FVector2D LookInput)
{
	SetControlRotation(GetControlRotation() + FRotator(-LookInput.Y, LookInput.X, 0));
}

void AMainCharacterController::OnFireInput()
{
	StartHitScan(Primary);
}

void AMainCharacterController::OnAlternateFireInput()
{
	StartHitScan(Alternate);
}

void AMainCharacterController::OnReloadInput()
{
	if (m_PlayerGun != nullptr)
		m_PlayerGun->ReloadGun();
}

void AMainCharacterController::OnJumpInput()
{
	if (m_ControlledPlayer != nullptr)
		m_ControlledPlayer->GetPlayerStateMachine()->SwitchState(UPlayerJumpingState::StaticClass());
}

void AMainCharacterController::OnKickInput()
{
	if (m_ControlledPlayer != nullptr)
		m_ControlledPlayer->OnKickInput();
}

void AMainCharacterController::OnDashInput()
{
	m_ControlledPlayer->OnDash();
}

void AMainCharacterController::StartHitScan(EFiringMode FiringMode)
{
	FHitResult hit;
	GetWorld()->LineTraceSingleByChannel(hit, m_CameraComponent->GetComponentTransform().GetLocation(),
		m_CameraComponent->GetComponentLocation() + m_CameraComponent->GetForwardVector() * m_TraceDistance,
		ECC_Visibility, m_QueryParams);

	if (m_PlayerGun != nullptr)
		m_PlayerGun->OnFireInput(hit, FiringMode);
	else
		GEngine->AddOnScreenDebugMessage(1, 5, FColor::Green, "GUN INVALID");
}
