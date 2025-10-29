#include "StatModifierSystem/Module.h"

#include "AkAudioEvent.h"
#include "Components/SFXManagerComponent.h"
#include "Components/VFXManagerComponent.h"
#include "StatModifierSystem/StatHandlerComponent.h"
#include "StatModifierSystem/StatModifierGroup.h"
#include "Worldgen/DungeonManager.h"

void UModule::ActivateModule(AActor* _ModuleOwner, ARoguelikeGameState* _GameState)
{
	ModuleOwner = _ModuleOwner;
	GameState = _GameState;
	m_StatHandler = _ModuleOwner->GetComponentByClass<UStatHandlerComponent>();

	ExistingConditionTypes.Empty();
	for (auto MyCondition : Conditions) ExistingConditionTypes.Add(MyCondition.ParentCondition);

	AddAudioVisuals();

	if (GameState == nullptr) return;
	
	//Normal Hits
	if (ExistingConditionTypes.Contains(EConditionType::OnTargetHitWithAnyProjectile))
	{
		GameState->GetDelegateData()->GetOnProjectileHitSuccessfulDelegate()->
		AddDynamic(this, &UModule::OnProjectileHitEnemy);
	}
	if (ExistingConditionTypes.Contains(EConditionType::OnTargetHitWithPrimaryProjectile))
	{
		GameState->GetDelegateData()->GetOnTargetHitWithProjectileDelegate()->
		AddDynamic(this, &UModule::OnProjectileHitTargetWithPrimary);
	}
	if (ExistingConditionTypes.Contains(EConditionType::OnTargetHitWithAlternateProjectile))
	{
		GameState->GetDelegateData()->GetOnTargetHitWithProjectileDelegate()->
		AddDynamic(this, &UModule::OnProjectileHitTargetWithAlternate);
	}
	if (ExistingConditionTypes.Contains(EConditionType::OnTargetHitWithMelee))
	{
		GameState->GetDelegateData()->GetOnMeleeKickHit()->
		AddDynamic(this, &UModule::OnTargetHitWithMelee);
	}

	//Crits
	if (ExistingConditionTypes.Contains(EConditionType::OnTargetCriticalHitWithAnyProjectile))
	{
		GameState->GetDelegateData()->GetOnTargetCriticalHitWithAnyProjectileDelegate()->
		AddDynamic(this, &UModule::OnTargetCriticalHitWithAnyProjectile);
	}
	if (ExistingConditionTypes.Contains(EConditionType::OnTargetCriticalHitWithPrimaryProjectile))
	{
		GameState->GetDelegateData()->GetOnTargetCriticalHitWithPrimaryProjectileDelegate()->
		AddDynamic(this, &UModule::OnTargetCriticalHitWithPrimaryProjectile);
	}
	if (ExistingConditionTypes.Contains(EConditionType::OnTargetCriticalHitWithAlternateProjectile))
	{
		GameState->GetDelegateData()->GetOnTargetCriticalHitWithAlternateProjectileDelegate()->
		AddDynamic(this, &UModule::OnTargetCriticalHitWithAlternateProjectile);
	}
	
	//Killing Stuff
	if (ExistingConditionTypes.Contains(EConditionType::OnTargetKilledWithAnything))
	{
		GameState->GetDelegateData()->GetOnTargetKilledDelegate()->
		AddDynamic(this, &UModule::OnTargetKilledWithAnything);
	}
	if (ExistingConditionTypes.Contains(EConditionType::OnTargetKilledWithMelee))
	{
		GameState->GetDelegateData()->GetOnTargetKilledWithMeleeDelegate()->
		AddDynamic(this, &UModule::OnTargetKilledWithMelee);
	}
	
	//Misc
	if (m_StatHandler) AddModifiersBasedOnCondition(m_StatHandler, EConditionType::OnEquipped);
	if (ExistingConditionTypes.Contains(EConditionType::OnDashStart))
	{
		GameState->GetDelegateData()->GetOnDashStart()->
		AddDynamic(this, &UModule::OnDashStart);
	}
	if (ExistingConditionTypes.Contains(EConditionType::OnDashEnd))
	{
    	GameState->GetDelegateData()->GetOnDashEnd()->
    	AddDynamic(this, &UModule::OnDashEnd);
    }
	if (ExistingConditionTypes.Contains(EConditionType::OnReloadStart))
	{
		GameState->GetDelegateData()->GetOnReloadStart()->
		AddDynamic(this, &UModule::OnReloadStart);
	}
	if (ExistingConditionTypes.Contains(EConditionType::OnReloadEnd))
	{
		GameState->GetDelegateData()->GetOnReloadEnd()->
		AddDynamic(this, &UModule::OnReloadEnd);
	}
	if (ExistingConditionTypes.Contains(EConditionType::OnAirTimeStart))
	{
		GameState->GetDelegateData()->GetOnAirTimeStart()->
		AddDynamic(this, &UModule::OnAirTimeStart);
	}
	if (ExistingConditionTypes.Contains(EConditionType::OnAirTimeEnd))
	{
		GameState->GetDelegateData()->GetOnAirTimeEnd()->
		AddDynamic(this, &UModule::OnAirTimeEnd);
	}
	if (ExistingConditionTypes.Contains(EConditionType::OnFireAnyProjectile))
	{
		GameState->GetDelegateData()->GetOnFireAnyProjectile()->
		AddDynamic(this, &UModule::OnFireAnyProjectile);
	}
	
	isActivated = true;
	
	if (m_StatHandler) m_StatHandler->AddModule(this);
}

void UModule::DectivateModule()
{
	if (!ModuleOwner)
	{
		return;
	}

	// Massive safety check
	if (UWorld* World = GetWorld())
	{
		if (ARoguelikeGameState* State = World->GetGameState<ARoguelikeGameState>())
		{
			GameState = State;
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("Failed to get ARoguelikeGameState from world."));
			return;
		}
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("GetWorld() returned null."));
		return;
	}

	RemoveAudioVisuals();

	//Normal Hits
	if (ExistingConditionTypes.Contains(EConditionType::OnTargetHitWithAnyProjectile))
	{
		GameState->GetDelegateData()->GetOnProjectileHitSuccessfulDelegate()->
		RemoveDynamic(this, &UModule::OnProjectileHitEnemy);
	}
	if (ExistingConditionTypes.Contains(EConditionType::OnTargetHitWithPrimaryProjectile))
	{
		GameState->GetDelegateData()->GetOnTargetHitWithProjectileDelegate()->
		RemoveDynamic(this, &UModule::OnProjectileHitTargetWithPrimary);
	}
	if (ExistingConditionTypes.Contains(EConditionType::OnTargetHitWithAlternateProjectile))
	{
		GameState->GetDelegateData()->GetOnTargetHitWithProjectileDelegate()->
		RemoveDynamic(this, &UModule::OnProjectileHitTargetWithAlternate);
	}
	if (ExistingConditionTypes.Contains(EConditionType::OnTargetHitWithMelee))
	{
		GameState->GetDelegateData()->GetOnMeleeKickHit()->
		RemoveDynamic(this, &UModule::OnTargetHitWithMelee);
	}

	//Crits
	if (ExistingConditionTypes.Contains(EConditionType::OnTargetCriticalHitWithAnyProjectile))
	{
		GameState->GetDelegateData()->GetOnTargetCriticalHitWithAnyProjectileDelegate()->
		RemoveDynamic(this, &UModule::OnTargetCriticalHitWithAnyProjectile);
	}
	if (ExistingConditionTypes.Contains(EConditionType::OnTargetCriticalHitWithPrimaryProjectile))
	{
		GameState->GetDelegateData()->GetOnTargetCriticalHitWithPrimaryProjectileDelegate()->
		RemoveDynamic(this, &UModule::OnTargetCriticalHitWithPrimaryProjectile);
	}
	if (ExistingConditionTypes.Contains(EConditionType::OnTargetCriticalHitWithAlternateProjectile))
	{
		GameState->GetDelegateData()->GetOnTargetCriticalHitWithAlternateProjectileDelegate()->
		RemoveDynamic(this, &UModule::OnTargetCriticalHitWithAlternateProjectile);
	}
	
	//Death Stuff
	if (ExistingConditionTypes.Contains(EConditionType::OnTargetKilledWithAnything))
	{
		GameState->GetDelegateData()->GetOnTargetKilledDelegate()->
		RemoveDynamic(this, &UModule::OnTargetKilledWithAnything);
	}
	if (ExistingConditionTypes.Contains(EConditionType::OnTargetKilledWithMelee))
	{
		GameState->GetDelegateData()->GetOnTargetKilledWithMeleeDelegate()->
		RemoveDynamic(this, &UModule::OnTargetKilledWithMelee);
	}
	
	//Misc
	if (ExistingConditionTypes.Contains(EConditionType::OnEquipped))
	{
		if (m_StatHandler) RemoveStatModifiers(m_StatHandler);
	}
	if (ExistingConditionTypes.Contains(EConditionType::OnDashStart))
	{
		GameState->GetDelegateData()->GetOnDashStart()->
		RemoveDynamic(this, &UModule::OnDashStart);
	}
	if (ExistingConditionTypes.Contains(EConditionType::OnDashEnd))
	{
		GameState->GetDelegateData()->GetOnDashEnd()->
		RemoveDynamic(this, &UModule::OnDashEnd);
	}
	if (ExistingConditionTypes.Contains(EConditionType::OnReloadStart))
	{
		GameState->GetDelegateData()->GetOnReloadStart()->
		RemoveDynamic(this, &UModule::OnReloadStart);
	}
	if (ExistingConditionTypes.Contains(EConditionType::OnReloadEnd))
	{
		GameState->GetDelegateData()->GetOnReloadEnd()->
		RemoveDynamic(this, &UModule::OnReloadEnd);
	}
	if (ExistingConditionTypes.Contains(EConditionType::OnAirTimeStart))
	{
		GameState->GetDelegateData()->GetOnAirTimeStart()->
		RemoveDynamic(this, &UModule::OnAirTimeStart);
	}
	if (ExistingConditionTypes.Contains(EConditionType::OnAirTimeEnd))
	{
		GameState->GetDelegateData()->GetOnAirTimeEnd()->
		RemoveDynamic(this, &UModule::OnAirTimeEnd);
	}
	if (ExistingConditionTypes.Contains(EConditionType::OnFireAnyProjectile))
	{
		GameState->GetDelegateData()->GetOnFireAnyProjectile()->
		RemoveDynamic(this, &UModule::OnFireAnyProjectile);
	}
	
	isActivated = false;

	if (m_StatHandler) m_StatHandler->RemoveModule(this);
}


//Events you can bind to
void UModule::OnProjectileHitEnemy(UStatHandlerComponent* TargetStatHandler)
{
	AddModifiersBasedOnCondition(TargetStatHandler, EConditionType::OnTargetHitWithAnyProjectile);
}

void UModule::OnProjectileHitTargetWithPrimary(UStatHandlerComponent* TargetStatHandler, EFiringMode FiringMode)
{
	if (FiringMode != Primary) return; //bruh
	AddModifiersBasedOnCondition(TargetStatHandler, EConditionType::OnTargetHitWithPrimaryProjectile);
}

void UModule::OnProjectileHitTargetWithAlternate(UStatHandlerComponent* TargetStatHandler, EFiringMode FiringMode)
{
	if (FiringMode != Alternate) return; //bruh
	AddModifiersBasedOnCondition(TargetStatHandler, EConditionType::OnTargetHitWithAlternateProjectile);
}

void UModule::OnTargetHitWithMelee(UStatHandlerComponent* TargetStatHandler)
{
	AddModifiersBasedOnCondition(TargetStatHandler, EConditionType::OnTargetHitWithMelee);
}

void UModule::OnTargetCriticalHitWithAnyProjectile(UStatHandlerComponent* StatHandlerOfAttacker, UStatHandlerComponent* StatHandlerOfVictim)
{
	AddModifiersBasedOnCondition(StatHandlerOfAttacker, EConditionType::OnTargetCriticalHitWithAnyProjectile);
}

void UModule::OnTargetCriticalHitWithPrimaryProjectile(UStatHandlerComponent* StatHandlerOfAttacker, UStatHandlerComponent* StatHandlerOfVictim)
{
	AddModifiersBasedOnCondition(StatHandlerOfAttacker, EConditionType::OnTargetCriticalHitWithPrimaryProjectile);
}

void UModule::OnTargetCriticalHitWithAlternateProjectile(UStatHandlerComponent* StatHandlerOfAttacker, UStatHandlerComponent* StatHandlerOfVictim)
{
	AddModifiersBasedOnCondition(StatHandlerOfAttacker, EConditionType::OnTargetCriticalHitWithAlternateProjectile);
}

void UModule::OnTargetKilledWithAnything(AActor* TargetKilled, AActor* Killer)
{
	if (!Killer) return;
	UStatHandlerComponent* StatHandler = Killer->GetComponentByClass<UStatHandlerComponent>();
	AddModifiersBasedOnCondition(StatHandler, EConditionType::OnTargetKilledWithAnything);
}

void UModule::OnTargetKilledWithMelee(AActor* TargetKilled, AActor* Killer)
{
	if (!Killer) return;
	UStatHandlerComponent* StatHandler = Killer->GetComponentByClass<UStatHandlerComponent>();
	AddModifiersBasedOnCondition(StatHandler, EConditionType::OnTargetKilledWithMelee);
}

void UModule::OnFireAnyProjectile(UStatHandlerComponent* TargetStatHandler)
{
	AddModifiersBasedOnCondition(TargetStatHandler, EConditionType::OnFireAnyProjectile);
}

void UModule::OnDashStart(UStatHandlerComponent* TargetStatHandler)
{
	AddModifiersBasedOnCondition(TargetStatHandler, EConditionType::OnDashStart);
}

void UModule::OnDashEnd(UStatHandlerComponent* TargetStatHandler)
{
	AddModifiersBasedOnCondition(TargetStatHandler, EConditionType::OnDashEnd);
}

void UModule::OnReloadStart(UStatHandlerComponent* TargetStatHandler)
{
	AddModifiersBasedOnCondition(TargetStatHandler, EConditionType::OnReloadStart);
}

void UModule::OnReloadEnd(UStatHandlerComponent* TargetStatHandler)
{
	AddModifiersBasedOnCondition(TargetStatHandler, EConditionType::OnReloadEnd);
}

void UModule::OnAirTimeStart(UStatHandlerComponent* TargetStatHandler)
{
	AddModifiersBasedOnCondition(TargetStatHandler, EConditionType::OnAirTimeStart);
}

void UModule::OnAirTimeEnd(UStatHandlerComponent* TargetStatHandler)
{
	AddModifiersBasedOnCondition(TargetStatHandler, EConditionType::OnAirTimeEnd);
}


//Stat Modifier Stuff (not sure what to name this part lol)
void UModule::AddModifiersBasedOnCondition(UStatHandlerComponent* TargetStatHandler, EConditionType Condition)
{
	if (!TargetStatHandler) return;
	
	for (auto MyCondition : Conditions)
	{
		if (MyCondition.ParentCondition != Condition) continue;
		
		float RandomFloat = FMath::RandRange(0.0f, 1.0f);
		if (RandomFloat > MyCondition.ChanceOfConditionBeingMet) continue;
		
		AddStatModifiers(TargetStatHandler, MyCondition);
	}
}

void UModule::AddStatModifiers(UStatHandlerComponent* TargetStatHandler, FCondition M_Condition)
{
	for (auto StatModifierClass : M_Condition.StatModifiersOnConditionActivation)
	{
		if (!StatModifierClass) return; // should NOT happen.
		
		UStatModifier* StatModifierObject = NewObject<UStatModifier>(this, StatModifierClass);
		StatModifierObject->Init();

		//if stat modifier only activates on stunned enemies, 
		
		TargetStatHandler->TryPushStatModifier(StatModifierObject);
		SingularPotentialStatModifierToRevertOnRemoval.Add(StatModifierObject);
	}

	for (auto StatModifierGroupClass : M_Condition.StatModifierGroupsOnConditionActivation)
	{
		UStatModifierGroup* StatModifierGroupObject = NewObject<UStatModifierGroup>(this, StatModifierGroupClass);
		StatModifierGroupObject->CreateStatModifierObjectsFromClasses();
		TargetStatHandler->TryPushStatModifierGroup(StatModifierGroupObject);
		GroupPotentialStatModifierToRevertOnRemoval.Add(StatModifierGroupObject);
	}
}

void UModule::RemoveStatModifiers(UStatHandlerComponent* TargetStatHandler)
{	
	for (auto StatModifierObject : SingularPotentialStatModifierToRevertOnRemoval)
		TargetStatHandler->PopStatModifierAsObjectType(StatModifierObject);

	for (auto StatModifierGroupObject : GroupPotentialStatModifierToRevertOnRemoval)
		TargetStatHandler->PopStatModifierGroupAsObjectType(StatModifierGroupObject);

	SingularPotentialStatModifierToRevertOnRemoval.Empty();
	GroupPotentialStatModifierToRevertOnRemoval.Empty();
}


//Audio Visuals
void UModule::AddAudioVisuals()
{
	VfxManager = m_StatHandler->GetOwner()->GetComponentByClass<UVFXManagerComponent>();
	if (VfxManager)
	{
		for (auto Vfx : AudioVisuals.VFXs)
		{
			if (!VfxManager->GetCurrentVFXData().Contains(Vfx.Key)) continue;
			if (!Vfx.Value) continue;
			VfxManager->GetCurrentVFXData()[Vfx.Key] = Vfx.Value;
		}
	}
	
	SfxManager = m_StatHandler->GetOwner()->GetComponentByClass<USFXManagerComponent>();
	if (SfxManager)
	{
		for (auto Sfx : AudioVisuals.SFXs)
		{
			if (!SfxManager->GetCurrentSFXData().Contains(Sfx.Key)) continue;
			if (!Sfx.Value) continue;
			SfxManager->GetCurrentSFXData()[Sfx.Key] = Sfx.Value;
		}
	}
}

void UModule::RemoveAudioVisuals()
{
	if (VfxManager)
	{
		for (auto Vfx : VfxManager->GetCurrentVFXData())
		{
			if (!AudioVisuals.VFXs.Contains(Vfx.Key) || !AudioVisuals.VFXs[Vfx.Key]) continue;
			if (!VfxManager->GetDefaultVFXData().Contains(Vfx.Key)) continue;
			VfxManager->GetCurrentVFXData()[Vfx.Key] = VfxManager->GetDefaultVFXData()[Vfx.Key];
		}
	}
	
	if (SfxManager)
	{
		for (auto Sfx : SfxManager->GetCurrentSFXData())
		{
			if (!AudioVisuals.SFXs.Contains(Sfx.Key) || !AudioVisuals.SFXs[Sfx.Key]) continue;
			if (!SfxManager->GetDefaultSFXData().Contains(Sfx.Key)) continue;
			SfxManager->GetCurrentSFXData()[Sfx.Key] = SfxManager->GetDefaultSFXData()[Sfx.Key];
		}
	}
}


//Getters
FString UModule::GetModuleName()
{
	return ModuleName;
}

FString UModule::GetModuleDescription()
{
	return ModuleDescription;
}

FIntPoint UModule::GetDimensions()
{
	return Dimensions;
}

EWeaponType UModule::GetWeaponType()
{
	return WeaponType;
}

EExclusivityType UModule::GetExclusivityType()
{
	return ExclusivityType;
}
