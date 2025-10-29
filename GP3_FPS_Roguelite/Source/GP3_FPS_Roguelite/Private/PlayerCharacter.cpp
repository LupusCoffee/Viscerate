#include "GP3_FPS_Roguelite/Public/PlayerCharacter.h"
#include "MainCharacterController.h"
#include "PlayerHUD.h"
#include "RogueliteGameInstance.h"
#include "Components/CapsuleComponent.h"
#include "Components/GunComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "MetaProgression/EUpgradeType.h"
#include "MetaProgression/UpgradeManager.h"
#include "RE_CPP_Grid/InventoryComponent.h"
#include "RE_CPP_Grid/InventoryComponentOwner.h"
#include "States/PlayerDeadState.h"
#include "States/PlayerIdleState.h"
#include "States/PlayerJumpingState.h"
#include "States/PlayerKickingState.h"
#include "States/PlayerRunningState.h"
#include "Worldgen/DungeonManager.h"

APlayerCharacter::APlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	b_CanDash = true;

	InventoryOwnerComponent = CreateDefaultSubobject<UInventoryOwnerComponent>(TEXT("InventoryOwnerComponent"));
	InventoryOwnerComponent->SetIsReplicated(true);
	
	bReplicates      = true;
	bAlwaysRelevant = true;
}

void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	m_CharacterMovement = FindComponentByClass<UCharacterMovementComponent>();
	
	ApplyUpgradesToStats();
	SubscribeToEvents();
	m_PlayerController = Cast<AMainCharacterController>(GetController());
	m_PlayerStateMachine = NewObject<UPlayerStateMachine>(this);
	m_PlayerStateMachine->InitStateMachine(this);

	TArray<USkeletalMeshComponent*> SkeletalMeshComponents;
	GetComponents<USkeletalMeshComponent>(SkeletalMeshComponents);
	for (USkeletalMeshComponent* mesh : SkeletalMeshComponents)
	{
		if (mesh->ComponentHasTag(m_CharacterMeshTag))
			m_CharacterMeshComponent = mesh;
		else if (mesh->ComponentHasTag(m_MeleeLegSkeletalMeshTag))
			m_MeleeLegSkeletalMeshComponent = mesh;
		else if (mesh->ComponentHasTag(m_GunMeshTag))
			m_GunSkeletalMeshComponent = mesh;
	}

	TArray<USceneComponent*> SceneComponents;
	GetComponents(SceneComponents);
	for (USceneComponent* SceneComponent : SceneComponents)
	{
		if (SceneComponent->ComponentHasTag("Melee Hit Location"))
			m_MeleeHitStartLocationSceneComponent = SceneComponent;
	}
	
	m_MeleeLegSkeletalMeshComponent->SetVisibility(false, true);
	
	m_GunComponent = FindComponentByClass<UGunComponent>();
	m_CameraComponent = FindComponentByClass<UCameraComponent>();
	m_HealthComponent = FindComponentByClass<UHealthComponent>();
	m_InventoryComponent = FindComponentByClass<UInventoryComponent>();
	m_StatHandlerComponent = FindComponentByClass<UStatHandlerComponent>();
	m_VFXManager = FindComponentByClass<UVFXManagerComponent>();
	m_GunComponent->InitializeGunComponent(m_GunSkeletalMeshComponent,
		m_PlayerController, m_VFXManager);
	m_PlayerHUD = Cast<APlayerHUD>(m_PlayerController->GetHUD());
	m_PlayerHUD->InitPlayerHUD(m_GunComponent);

	m_CurrentMoveSpeed = DefaultMoveSpeed;

	SetupInventory();
	
	URogueliteGameInstance* GI = Cast<URogueliteGameInstance>(GetGameInstance());
    UUpgradeManager* UM = GI ? GI->GetUpgradeManager() : nullptr;
    if (UM)
    {
	    int32 HPLevel = UM->GetCurrentLevel(EUpgradeType::HP);
    	int32 MoveCost = UM->GetCostForNextLevel(EUpgradeType::MoveSpeed);
    	UE_LOG(LogTemp, Log, TEXT("HP level = %d, MoveSpeed cost to next = %d"), HPLevel, MoveCost);
    }
	
	if (m_CameraComponent)
	{
		DefaultFOV = m_CameraComponent->FieldOfView;
	}
	else if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		DefaultFOV = PC->PlayerCameraManager->GetFOVAngle();
	}

	FOVPhase = 0;
	FOVPhaseElapsed = 0.f;

	FString CurrentLevelName = GetWorld()->GetMapName();
	CurrentLevelName.RemoveFromStart(GetWorld()->StreamingLevelsPrefix); // removes "UEDPIE_0_" in PIE mode

	if (CurrentLevelName == "ZonghaoHubLevel")
	{
		if (UDungeonManager* DM = GI->GetSubsystem<UDungeonManager>())
		{
			UE_LOG(LogTemp, Warning, TEXT("Starting New Run in level %s"), *GetWorld()->GetMapName());
			DM->StartNewRun();
		}
	}
}

void APlayerCharacter::SubscribeToEvents()
{
	m_GameState = Cast<ARoguelikeGameState>(GetWorld()->GetGameState());
}

void APlayerCharacter::UnsubscribeFromEvents()
{
	m_GameState = nullptr;
}


void APlayerCharacter::SetupInventory()
{
	// Inventory setup
	UInventoryComponent* InvComp = InventoryOwnerComponent->GetInventoryComponent();

	InventoryOwnerComponent->InventoryComponent->Items.SetNum(InventoryOwnerComponent->InventoryComponent->Columns * InventoryOwnerComponent->InventoryComponent->Rows);
	//InvComp->Items.SetNum(InvComp->Columns * InvComp->Rows);

	URogueliteGameInstance* Instance = Cast<URogueliteGameInstance>(GetWorld()->GetGameInstance());
	if (!Instance) return;

	UDungeonManager* DM = Instance->GetSubsystem<UDungeonManager>();
	if (!DM) return;

	if (DM->RestoreModulesBackup().Num() > 0)
	{
		UE_LOG(LogTemp, Log, TEXT("RESTORING INVENTORY"));
		InvComp->ReplaceItemArray(DM->RestoreModulesBackup());
	}
	else
	{
		UE_LOG(LogTemp, Log, TEXT("NO INVENTORY TO RESTORE"));
	}

	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (PC && InventoryWidgetClass)
	{
		InventoryWidget = Cast<UInventoryWidget>(CreateWidget(PC, InventoryWidgetClass));
		InventoryWidget->AddToViewport();
		InventoryWidget->SetVisibility(ESlateVisibility::Hidden);
	}
}


void APlayerCharacter::OpenPlayerAndChestInventory(UInventoryComponent* OtherInv)
{
	InventoryWidget->ClearGrids();

	// Player grid, half width
	InventoryWidget->AddInventoryGrid(
		InventoryOwnerComponent->GetInventoryComponent(), 
		0.5f
	);

	// Shop grid, half width
	InventoryWidget->AddInventoryGrid(
		OtherInv,
		0.5f
	);

	InventoryWidget->SetVisibility(ESlateVisibility::Visible);
}


void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	CheckForDeath();
	CheckForAirTime();
	m_PlayerStateMachine->UpdateStateMachine(DeltaTime);
	
	if (FOVPhase == 1)
	{
		FOVPhaseElapsed += DeltaTime;
		float Alpha = FMath::Clamp(FOVPhaseElapsed / RampUpTime, 0.f, 1.f);
		float NewFOV = FMath::Lerp(DefaultFOV, DashFOV, Alpha);

		if (m_CameraComponent)
			m_CameraComponent->SetFieldOfView(NewFOV);
		
		if (Alpha >= 1.0f)
		{
			FOVPhase = 2;
			FOVPhaseElapsed = 0.f;
		}
	}
	else if (FOVPhase == 2)
	{
		FOVPhaseElapsed += DeltaTime;
		if (FOVPhaseElapsed >= PeakHoldTime)
		{
			FOVPhase = 3;
			FOVPhaseElapsed = 0.f;
		}
	}
	else if (FOVPhase == 3)
	{
		FOVPhaseElapsed += DeltaTime;
		float Alpha = FMath::Clamp(FOVPhaseElapsed / RampDownTime, 0.f, 1.f);
		float NewFOV = FMath::Lerp(DashFOV, DefaultFOV, Alpha);

		if (m_CameraComponent)
			m_CameraComponent->SetFieldOfView(NewFOV);
		
		if (Alpha >= 1.0f)
		{
			FOVPhase = 0;
			FOVPhaseElapsed = 0.f;

			if (m_CameraComponent)
				m_CameraComponent->SetFieldOfView(DefaultFOV);
		}
	}
}

void APlayerCharacter::CheckForDeath()
{
	if (m_HealthComponent->IsActorDead())
		OnPlayerDied();
}

void APlayerCharacter::CheckForAirTime() //todo: should be in its own "movement" component
{
	m_IsFallingThisTick = GetCharacterMovementComponent()->IsFalling();

	//Air Time Start: if we weren't falling last tick, but we are falling this tick
	if (!m_IsFallingLastTick && m_IsFallingThisTick)
		m_GameState->GetDelegateData()->GetOnAirTimeStart()->Broadcast(GetStatHandlerComponent());
	//Air Time End: if we were falling last tick, but we are not falling this tick
	if (m_IsFallingLastTick && !m_IsFallingThisTick)
		m_GameState->GetDelegateData()->GetOnAirTimeEnd()->Broadcast(GetStatHandlerComponent());

	m_IsFallingLastTick = m_IsFallingThisTick;
}


UPlayerStateMachine* APlayerCharacter::GetPlayerStateMachine() const
{
	return m_PlayerStateMachine;
}

UGunComponent* APlayerCharacter::GetGunComponent()
{
	if (m_GunComponent == nullptr)
	{
		m_GunComponent = FindComponentByClass<UGunComponent>();
		return m_GunComponent;
	}
	return m_GunComponent;
}

UCharacterMovementComponent* APlayerCharacter::GetCharacterMovementComponent()
{
	return m_CharacterMovement;
}

UInventoryComponent* APlayerCharacter::GetInventoryComponent()
{
	return m_InventoryComponent;
}


UStatHandlerComponent* APlayerCharacter::GetStatHandlerComponent()
{
	return m_StatHandlerComponent;
}

ARoguelikeGameState* APlayerCharacter::GetGameState()
{
	return m_GameState;
}

void APlayerCharacter::ToggleCanKick(bool CanKick)
{
	m_CanKick = CanKick;
}

float APlayerCharacter::GetMoveSpeed() const
{
	return DefaultMoveSpeed;
}

float APlayerCharacter::GetCurrentMoveSpeed() const
{
	return m_CurrentMoveSpeed;
}

float APlayerCharacter::GetMeleeDamage() const
{
	return ScaledMeleeDamage;
}

float APlayerCharacter::GetMeleeSpeed() const
{
	return m_MeleeSpeed;
}

float APlayerCharacter::GetMeleeDamageMultiplierBelow50PercentHP() const
{
	return MeleeAttackDamageMultiplierBelow50PercentHP;
}

float APlayerCharacter::GetMeleeStunDamageMultiplier() const
{
	return m_MeleeStunDamageMultiplier;
}

float APlayerCharacter::GetMeleeHitBoxRadius() const
{
	return m_MeleeHitBoxRadius;
}

float APlayerCharacter::GetMeleeHitBoxCastDistance() const
{
	return m_MeleeHitBoxCastDistance;
}

USkeletalMeshComponent* APlayerCharacter::GetMeleeLegSkeletalMeshComponent() const
{
	return m_MeleeLegSkeletalMeshComponent;
}

USkeletalMeshComponent* APlayerCharacter::GetCharacterStaticMeshComponent() const
{
	return m_CharacterMeshComponent;
}

USkeletalMeshComponent* APlayerCharacter::GetGunSkeletalMeshComponent() const
{
	return m_GunSkeletalMeshComponent;
}

USceneComponent* APlayerCharacter::GetMeleeHitStartLocationSceneComponent() const
{
	return m_MeleeHitStartLocationSceneComponent;
}

UCameraComponent* APlayerCharacter::GetCameraComponent()
{
	return m_CameraComponent;
}

//Setters
void APlayerCharacter::SetCurrentMoveSpeed(float Value)
{
	m_CurrentMoveSpeed = Value;
}

void APlayerCharacter::SetMeleeDamage(float Value)
{
	ScaledMeleeDamage = Value;
}

void APlayerCharacter::SetMeleeSpeed(float Value)
{
	m_MeleeSpeed = Value;
}

void APlayerCharacter::SetMeleeDamageMultiplierBelow50PercentHP(float Value)
{
	MeleeAttackDamageMultiplierBelow50PercentHP = Value;
}

void APlayerCharacter::IncreaseMoveSpeed(float Multiplier)
{
	m_CurrentMoveSpeed *= Multiplier;
}

void APlayerCharacter::ResetMoveSpeed()
{
	m_CurrentMoveSpeed = DefaultMoveSpeed;
}

void APlayerCharacter::OnMoveInputStarted()
{
	if ((!m_PlayerStateMachine->GetIsJumping() || m_PlayerStateMachine->GetIsIdle()) && !m_PlayerStateMachine->GetIsDead())
		m_PlayerStateMachine->SwitchState(UPlayerRunningState::StaticClass());
}

void APlayerCharacter::OnMoveInputFinished()
{
	if ((!m_PlayerStateMachine->GetIsJumping() || m_PlayerStateMachine->GetIsRunning()) && !m_PlayerStateMachine->GetIsDead())
		m_PlayerStateMachine->SwitchState(UPlayerIdleState::StaticClass());
}

void APlayerCharacter::OnKickInput()
{
	if (m_CanKick)
	{
		m_GunComponent->OnPlayerKicked();
		m_PlayerStateMachine->SwitchState(UPlayerKickingState::StaticClass());
	}
}

void APlayerCharacter::OnJumpInput()
{
	if (!(m_PlayerStateMachine->GetIsJumping() && m_PlayerStateMachine->GetIsDead()))
		m_PlayerStateMachine->SwitchState(UPlayerJumpingState::StaticClass());
}

void APlayerCharacter::OnPlayerDied()
{
	m_GameState->GetDelegateData()->GetOnPlayerDiedDelegate()->Broadcast();
	m_PlayerStateMachine->SwitchState(UPlayerDeadState::StaticClass());
}

void APlayerCharacter::MovePlayer()
{
	float ForwardInput = m_PlayerController->GetControllerMovementVector().Y;
	float RightInput = m_PlayerController->GetControllerMovementVector().X;

	m_MovementVector = GetActorForwardVector() * ForwardInput + GetActorRightVector() * RightInput;
	m_CharacterMovement->AddInputVector(m_MovementVector * m_CurrentMoveSpeed * 1000);
}

FVector APlayerCharacter::GetCharacterMovementVector()
{
	return m_MovementVector;
}

TArray<FItemPosition> APlayerCharacter::GetInventoryBackup()
{
	return InventoryOwnerComponent->InventoryComponent->GetAllItems();
}

void APlayerCharacter::ToggleInventory()
{
	InventoryOwnerComponent->ToggleInventoryVisibility_Implementation();
}

void APlayerCharacter::ApplyUpgradesToStats()
{
	URogueliteGameInstance* RGI = Cast<URogueliteGameInstance>(GetGameInstance());
	if (!RGI) return;

	UUpgradeManager* UM = RGI->GetUpgradeManager();
	if (!UM) return;
	

	float MaxHealthPct = UM->GetCurrentModifierValue(EUpgradeType::HP);
	if (UHealthComponent* HC = FindComponentByClass<UHealthComponent>())
	{
		// This is run every time a new level is loaded.
		// Ideally BEFORE any modules are added.
		
		HC->ResetMultiplier();
		HC->AddMaxHealth(MaxHealthPct, true);
	}
	
    // Additive stats.
	
	// Stores the data as 10s and then converts to decimal
	// For example if datatable says 20, that will be a 0.2 reduction.
	
	float MoveSpeedPct = UM->GetCurrentModifierValue(EUpgradeType::MoveSpeed);
	DefaultMoveSpeed = m_MoveSpeed * (1.0f + MoveSpeedPct * 0.01f);
	ScaledAcceleration = m_Acceleration * (1.0f + MoveSpeedPct * 0.01f);

	if (GetCharacterMovementComponent())
	{
		GetCharacterMovementComponent()->MaxWalkSpeed = DefaultMoveSpeed;
		GetCharacterMovementComponent()->MaxAcceleration = ScaledAcceleration;
	}
	else
	{
		if (UCharacterMovementComponent* MC = FindComponentByClass<UCharacterMovementComponent>())
		{
			MC->MaxWalkSpeed = DefaultMoveSpeed;
			MC->MaxAcceleration = ScaledAcceleration;
		}
	}

	m_CurrentMoveSpeed = DefaultMoveSpeed;

	float DashDistance = UM->GetCurrentModifierValue(EUpgradeType::DashDistance);
	ScaledDashDistance = m_DashDistance * (1.0f + DashDistance * 0.01f);

	float DashCooldown = UM->GetCurrentModifierValue(EUpgradeType::DashCooldown);
	ScaledDashCooldownTime = m_DashCooldownTime * (1.0f - DashCooldown * 0.01f); // Negative because it is a reduction

	float MeleeDamagePct = UM->GetCurrentModifierValue(EUpgradeType::MeleeDamage);
	ScaledMeleeDamage = m_MeleeDamage * (1.0f + MeleeDamagePct * 0.01f);
	
	// float StunDamagePct = UM->GetCurrentModifierValue(EUpgradeType::MeleePoiseDamage);
	// ScaledMeleeStunDamageMultiplier = m_MeleeStunDamageMultiplier * (1.0f + StunDamagePct * 0.01f);
}

void APlayerCharacter::OnDash()
{
	UE_LOG(LogTemp, Log, TEXT("PLAYER DASHED"));
	if (!b_CanDash) return;

	m_HealthComponent->IsInvulnerable = true;
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_GameTraceChannel2, ECR_Ignore);

	OnDashStarted();
	m_GameState->GetDelegateData()->GetOnDashStart()->Broadcast(GetStatHandlerComponent());
	
	GetCharacterMovement()->GroundFriction = 0.f;
	GetCharacterMovement()->BrakingFrictionFactor = 0.f;
	
	b_CanDash = false;

	FOVPhase = 1;                
	FOVPhaseElapsed = 0.f;
	
	if (m_CameraComponent)
		m_CameraComponent->SetFieldOfView(DefaultFOV);
	
	FVector DashDirection = GetLastMovementInputVector();
	if (DashDirection.IsNearlyZero())
	{
		const FRotator ControlRot = Controller->GetControlRotation();
		DashDirection = ControlRot.Vector();
	}
	// DashDirection.Z += 0.1f;
	DashDirection.Normalize();
	
	float ImpulseStrength = ScaledDashDistance;
	LaunchCharacter(DashDirection * ImpulseStrength, true, true);
	
	GetWorldTimerManager().SetTimer(
		StopDashTimerHandle,
		this,
		&APlayerCharacter::StopDashVelocity,
		0.1f,
		false
	);
	
	GetWorldTimerManager().SetTimer(
		DashDurationTimerHandle,
		this,
		&APlayerCharacter::ResetDash,
		ScaledDashCooldownTime,
		false
	);
}

void APlayerCharacter::StopDashVelocity()
{
	OnDashFinished();

	m_HealthComponent->IsInvulnerable = false;
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_GameTraceChannel2, ECR_Block);
	
	m_GameState->GetDelegateData()->GetOnDashEnd()->Broadcast(GetStatHandlerComponent());
	
	UCharacterMovementComponent* MoveComp = GetCharacterMovement();
	if (!MoveComp) 
		return;

	GetCharacterMovement()->GroundFriction = 8.f;
	GetCharacterMovement()->BrakingFrictionFactor = 2.f;
	
	FVector CurrentVel = MoveComp->Velocity;
	
	FVector HorizontalVel = FVector(CurrentVel.X, CurrentVel.Y, 0.f);
	
	float MaxAllowedSpeed = MoveComp->MaxWalkSpeed; 
	
	if (HorizontalVel.SizeSquared() > FMath::Square(MaxAllowedSpeed)) {
		HorizontalVel = HorizontalVel.GetSafeNormal() * MaxAllowedSpeed;
	}

	// kill Z velocity
	FVector NewVel = FVector(HorizontalVel.X, HorizontalVel.Y, 0);
	MoveComp->Velocity = NewVel;
}



void APlayerCharacter::ResetDash()
{
	b_CanDash = true;
}

float APlayerCharacter::GetCurrentHealth()
{
	if (!m_HealthComponent) return 200;
	return m_HealthComponent->GetCurrentHealth();
}

void APlayerCharacter::SetCurrentHealth(float Value)
{
	m_HealthComponent->SetCurrentHealth(Value);
}

void APlayerCharacter::MaximiseHealth()
{
	if (!m_HealthComponent) return;
	m_HealthComponent->MaximiseHealth();
}

UPlayerStateMachine* APlayerCharacter::GetPlayerStateMachine()
{
	return m_PlayerStateMachine;
}










