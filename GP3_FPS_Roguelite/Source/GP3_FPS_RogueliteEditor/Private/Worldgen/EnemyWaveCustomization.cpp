#include "Worldgen/EnemyWaveCustomization.h"
#include "DetailWidgetRow.h"
#include "DetailLayoutBuilder.h"
#include "IDetailChildrenBuilder.h"
#include "Widgets/Text/STextBlock.h"
#include "Worldgen/WaveEnemyType.h"
#include "Worldgen/WaveData.h"


TSharedRef<IDetailCustomization> FEnemyWaveCustomization::MakeInstance()
{
	return MakeShareable(new FEnemyWaveCustomization);
}

void FEnemyWaveCustomization::CustomizeDetails(IDetailLayoutBuilder& DetailBuilder)
{
	
}

/* FEnemyWaveCustomization::CustomizeHeader(
	TSharedRef<IPropertyHandle> StructPropertyHandle,
	FDetailWidgetRow& HeaderRow,
	IPropertyTypeCustomizationUtils& CustomizationUtils)
{
	// Default header display
	HeaderRow.NameContent()[StructPropertyHandle->CreatePropertyNameWidget()];
}*/

/*void FEnemyWaveCustomization::CustomizeChildren(
	TSharedRef<IPropertyHandle> StructPropertyHandle,
	IDetailChildrenBuilder& ChildBuilder,
	IPropertyTypeCustomizationUtils& CustomizationUtils)
{
	// Handle the EnemyWaveEntries array
	/*TSharedPtr<IPropertyHandle> EntriesHandle = StructPropertyHandle->GetChildHandle(
		GET_MEMBER_NAME_CHECKED(FEnemyWave, EnemyWaveEntries));

	if (EntriesHandle.IsValid())
	{
		//EntriesHandle->MarkHiddenByCustomization();

		const int32 NumEnemyTypes = static_cast<int32>(EEnemyType::Count);
		for (int Index = 0; Index < NumEnemyTypes; Index++)
		//for (int32 Index = 0; Index < NumberOfWaves; Index++)
		{
			TSharedPtr<IPropertyHandle> EntryHandle = EntriesHandle->GetChildHandle(Index);
			if (EntryHandle.IsValid())
			{
				ChildBuilder.AddProperty(EntryHandle.ToSharedRef());
			}
		}
	}

	// Add KillThresholdToNextWave property
	TSharedPtr<IPropertyHandle> ThresholdHandle = StructPropertyHandle->GetChildHandle(
		GET_MEMBER_NAME_CHECKED(FEnemyWave, KillThresholdToNextWave));

	if (ThresholdHandle.IsValid())
	{
		ChildBuilder.AddProperty(ThresholdHandle.ToSharedRef());
	}
}*/
