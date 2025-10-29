#pragma once

#include "CoreMinimal.h"
#include "NiagaraSystem.h"
#include "StatModifiableComponentBase.h"
#include "Components/ActorComponent.h"
#include "Enums/VFXType.h"
#include "VFXManagerComponent.generated.h"

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent), Blueprintable)
class GP3_FPS_ROGUELITE_API UVFXManagerComponent : public UStatModifiableComponentBase
{
	GENERATED_BODY()

public:
	UVFXManagerComponent();
	
	UFUNCTION(BlueprintCallable)
	TMap<TEnumAsByte<EVFXType>, UNiagaraSystem*>& GetDefaultVFXData();
	UFUNCTION(BlueprintCallable)
	TMap<TEnumAsByte<EVFXType>, UNiagaraSystem*>& GetCurrentVFXData();
	

protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "VFX Data for the Actor")
	TMap<TEnumAsByte<EVFXType>, UNiagaraSystem*> m_DefaultVFXData;
	UPROPERTY(BlueprintReadOnly, Category = "VFX Data for the Actor")
	TMap<TEnumAsByte<EVFXType>, UNiagaraSystem*> m_CurrentVFXData;
};
