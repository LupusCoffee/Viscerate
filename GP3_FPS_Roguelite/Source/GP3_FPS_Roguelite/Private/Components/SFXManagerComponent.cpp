#include "Components/SFXManagerComponent.h"


USFXManagerComponent::USFXManagerComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void USFXManagerComponent::BeginPlay()
{
	Super::BeginPlay();

	for (auto Vfx : m_DefaultSFXData)
		m_CurrentSFXData.FindOrAdd(Vfx.Key, Vfx.Value);
}

TMap<TEnumAsByte<ESFXType>, UAkAudioEvent*>& USFXManagerComponent::GetDefaultSFXData()
{
	return m_DefaultSFXData;
}

TMap<TEnumAsByte<ESFXType>, UAkAudioEvent*>& USFXManagerComponent::GetCurrentSFXData()
{
	return m_CurrentSFXData;
}	
