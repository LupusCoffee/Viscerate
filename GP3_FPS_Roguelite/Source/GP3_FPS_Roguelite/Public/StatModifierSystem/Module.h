#pragma once

#include "CoreMinimal.h"
#include "ActionEvent.h"
#include "StatModifierSystem/StatModifier.h"
#include "UObject/Object.h"
#include "Core/RoguelikeGameState.h"
#include "Module.generated.h"

class USFXManagerComponent;
class UVFXManagerComponent;
class UChildCondition;
class UStatModifierGroup;
class UStatHandlerComponent;


UENUM(BlueprintType)
enum EConditionType
{
	_TARGET_HITTING_oooooooooooooooooooooooooooooooo = 12 UMETA(DisplayName = "-- TARGET HITTING ---------------------------------"),
	OnTargetHitWithAnything						= 0,  //doesn't work
	OnTargetHitWithMelee						= 1,  //works!!
	OnTargetHitWithAnyProjectile				= 2,  //works!!
	OnTargetHitWithPrimaryProjectile			= 3,  //works!!
	OnTargetHitWithAlternateProjectile			= 4,  //works!!
	OnStunnedTargetHitWithPrimaryProjectile		= 23, //doesn't work
	OnStunnedTargetHitWithAlternateProjectile	= 24, //doesn't work
	OnTargetCriticalHitWithAnyProjectile		= 16, //works!!
	OnTargetCriticalHitWithPrimaryProjectile	= 17, //works!!
	OnTargetCriticalHitWithAlternateProjectile	= 18, //works!!

	_TARGET_KILLING_ooooooooooooooooooooooooooooooo = 13 UMETA(DisplayName = "-- TARGET KILLING ---------------------------------"),
	OnTargetKilledWithAnything					= 5,  //works!!
	OnTargetKilledWithMelee						= 6,  //works!!
	OnTargetKilledWithPrimaryFire				= 7,  //doesn't work - super easy to implement, literally 5 min
	OnTargetKilledWithAlternativeFire			= 8,  //doesn't work - super easy to implement, literally 5 min

	_MISC_oooooooooo0oooooooooooooooooooooooooooooo = 14 UMETA(DisplayName = "-- MISC -----------------------------------------"),
	OnEquipped									= 9,  //works!!
	OnReloadStart								= 10, //works!!
	OnReloadEnd									= 40, //works!!
	OnDashStart									= 11, //works!!
	OnDashEnd									= 41, //works!!
	OnAirTimeStart								= 19, //works!!
	OnAirTimeEnd								= 42, //works!!
	
	OnFireAnyProjectile							= 20, //works!!
	OnFirePrimaryProjectile						= 21, //doesn't work - probably super easy to implement, literally 5 min
	OnFireAlternateProjectile					= 22  //doesn't work - probably super easy to implement, literally 5 min
};

UENUM(BlueprintType)
enum EWeaponType
{
	Wep_None		= 0 UMETA(DisplayName = "None"),
	Wep_Melee		= 1 UMETA(DisplayName = "Melee"),
	Wep_Primary		= 2	UMETA(DisplayName = "Primary"),
	Wep_Alternate	= 3 UMETA(DisplayName = "Alternate"),
};

UENUM(BlueprintType)
enum EExclusivityType
{
	Ex_None			= 0 UMETA(DisplayName = "None"),
	Ex_Elemental	= 1 UMETA(DisplayName = "Elemental")
};	

USTRUCT(BlueprintType, Blueprintable)
struct FCondition
{
	GENERATED_BODY()
	
	FCondition() = default;
	
	UPROPERTY(EditDefaultsOnly) TEnumAsByte<EConditionType> ParentCondition = EConditionType::OnEquipped;
	UPROPERTY(EditDefaultsOnly, meta=(UIMin = "0.0", UIMax = "1.0")) float ChanceOfConditionBeingMet = 1.0f;
	UPROPERTY(EditDefaultsOnly) TArray<TSubclassOf<UStatModifier>> StatModifiersOnConditionActivation;
	UPROPERTY(EditDefaultsOnly) TArray<TSubclassOf<UStatModifierGroup>> StatModifierGroupsOnConditionActivation;
	UPROPERTY(VisibleAnywhere) TArray<TSubclassOf<UActionEvent>> ActionEventsOnConditionActivation;
	UPROPERTY(VisibleAnywhere, meta = (ToolTip = "The duration the child conditions are activated upon this condition activating."))
	float ConditionActivatedDuration = 0;
	UPROPERTY(VisibleAnywhere) TArray<UChildCondition*> ChildConditionsAvailableForActivationOnParentConditionActivation;
};


//TODO:
//- On Condition, in the next 3 seconds...
//- On Condition, additional conditions become available - ex: OnDash > for next 3 seconds, OnPrimaryProjectileHit > +30% MoveSpeed

UCLASS(Blueprintable)
class GP3_FPS_ROGUELITE_API UModule : public UObject
{
	GENERATED_BODY()
	UModule(const FObjectInitializer& ObjectInitializer){}

private:
	UPROPERTY(EditAnywhere) FString ModuleName;
	UPROPERTY(EditAnywhere) FString ModuleDescription;
	UPROPERTY(EditAnywhere) FIntPoint Dimensions = (1, 1);
	UPROPERTY(EditAnywhere) TEnumAsByte<EWeaponType> WeaponType;
	UPROPERTY(EditAnywhere) TEnumAsByte<EExclusivityType> ExclusivityType; 

	//TODO: change this to ChildCondition class instead
	UPROPERTY(EditDefaultsOnly) TArray<FCondition> Conditions;
	UPROPERTY() TArray<TEnumAsByte<EConditionType>> ExistingConditionTypes;

	UPROPERTY() UVFXManagerComponent* VfxManager = nullptr;
	UPROPERTY() USFXManagerComponent* SfxManager = nullptr;
	UPROPERTY(EditAnywhere, Category = "Audio Visuals") FAudioVisuals AudioVisuals;
	
	UPROPERTY() TArray<UStatModifier*> SingularPotentialStatModifierToRevertOnRemoval;
	UPROPERTY() TArray<UStatModifierGroup*> GroupPotentialStatModifierToRevertOnRemoval;
	
	UPROPERTY() AActor* ModuleOwner;
	UPROPERTY() ARoguelikeGameState* GameState;
	UPROPERTY() UStatHandlerComponent* m_StatHandler;
	
public:
	//Activating / Deactivating Modules
	UFUNCTION(BlueprintCallable) void ActivateModule(AActor* _ModuleOwner, ARoguelikeGameState* _GameState);
	UFUNCTION(BlueprintCallable) void DectivateModule();
	UFUNCTION(BlueprintCallable) void AddModifiersBasedOnCondition(UStatHandlerComponent* TargetStatHandler, EConditionType Condition);

	//Events to bind to
	UFUNCTION() void OnProjectileHitEnemy(UStatHandlerComponent* TargetStatHandler);
	UFUNCTION() void OnProjectileHitTargetWithPrimary(UStatHandlerComponent* TargetStatHandler, EFiringMode FiringMode); //bruh
	UFUNCTION() void OnProjectileHitTargetWithAlternate(UStatHandlerComponent* TargetStatHandler, EFiringMode FiringMode); //bruh
	UFUNCTION() void OnTargetHitWithMelee(UStatHandlerComponent* TargetStatHandler);
	UFUNCTION() void OnTargetCriticalHitWithAnyProjectile(UStatHandlerComponent* StatHandlerOfAttacker, UStatHandlerComponent* StatHandlerOfVictim);
	UFUNCTION() void OnTargetCriticalHitWithPrimaryProjectile(UStatHandlerComponent* StatHandlerOfAttacker, UStatHandlerComponent* StatHandlerOfVictim);
	UFUNCTION() void OnTargetCriticalHitWithAlternateProjectile(UStatHandlerComponent* StatHandlerOfAttacker, UStatHandlerComponent* StatHandlerOfVictim);
	UFUNCTION() void OnTargetKilledWithAnything(AActor* TargetKilled, AActor* Killer);
	UFUNCTION() void OnTargetKilledWithMelee(AActor* TargetKilled, AActor* Killer);
	UFUNCTION() void OnFireAnyProjectile(UStatHandlerComponent* TargetStatHandler);
	UFUNCTION() void OnDashStart(UStatHandlerComponent* TargetStatHandler);
	UFUNCTION() void OnDashEnd(UStatHandlerComponent* TargetStatHandler);
	UFUNCTION() void OnReloadStart(UStatHandlerComponent* TargetStatHandler);
	UFUNCTION() void OnReloadEnd(UStatHandlerComponent* TargetStatHandler);
	UFUNCTION() void OnAirTimeStart(UStatHandlerComponent* TargetStatHandler);
	UFUNCTION() void OnAirTimeEnd(UStatHandlerComponent* TargetStatHandler);

	//Stat Modifier Stuff (not sure what to name this part lol)
	UFUNCTION() void AddStatModifiers(UStatHandlerComponent* TargetStatHandler, FCondition M_Condition);
	UFUNCTION() void RemoveStatModifiers(UStatHandlerComponent* TargetStatHandler);

	//Audio Visuals
	UFUNCTION() void AddAudioVisuals();
	UFUNCTION() void RemoveAudioVisuals();
	
	//Getters
	UFUNCTION(BlueprintCallable) FString GetModuleName();
	UFUNCTION(BlueprintCallable) FString GetModuleDescription();
	UFUNCTION(BlueprintCallable) FIntPoint GetDimensions();
	UFUNCTION(BlueprintPure) EWeaponType GetWeaponType();
	UFUNCTION(BlueprintPure) EExclusivityType GetExclusivityType();

	bool isActivated;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
	UTexture2D* IconTexture;

};
