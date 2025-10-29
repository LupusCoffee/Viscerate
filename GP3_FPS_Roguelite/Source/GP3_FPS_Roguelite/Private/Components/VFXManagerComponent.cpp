#include "Components/VFXManagerComponent.h"


UVFXManagerComponent::UVFXManagerComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

TMap<TEnumAsByte<EVFXType>, UNiagaraSystem*>& UVFXManagerComponent::GetDefaultVFXData()
{
	return m_DefaultVFXData;
}

TMap<TEnumAsByte<EVFXType>, UNiagaraSystem*>& UVFXManagerComponent::GetCurrentVFXData()
{
	return m_CurrentVFXData;
}

void UVFXManagerComponent::BeginPlay()
{
	Super::BeginPlay();

	for (auto Vfx : m_DefaultVFXData)
		m_CurrentVFXData.FindOrAdd(Vfx.Key, Vfx.Value);
}

