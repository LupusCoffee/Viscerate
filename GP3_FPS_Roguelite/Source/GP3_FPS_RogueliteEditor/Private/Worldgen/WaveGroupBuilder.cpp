#include "Worldgen/WaveGroupBuilder.h"
#include "DetailLayoutBuilder.h"
#include "DetailWidgetRow.h"
#include "IDetailChildrenBuilder.h"
#include "Widgets/Text/STextBlock.h"

FWaveGroupBuilder::FWaveGroupBuilder(TSharedRef<IPropertyHandle> InWaveHandle, int32 InWaveIndex)
	: WaveHandle(InWaveHandle), WaveIndex(InWaveIndex)
{}

void FWaveGroupBuilder::GenerateHeaderRowContent(FDetailWidgetRow& NodeRow)
{
	/*NodeRow.NameContent()
	[
		SNew(STextBlock)
		.Text(FText::FromString(FString::Printf(TEXT("Wave %d"), WaveIndex + 1)))
		.Font(IDetailLayoutBuilder::GetDetailFont())
	];*/
}

void FWaveGroupBuilder::GenerateChildContent(IDetailChildrenBuilder& ChildrenBuilder)
{
	/*uint32 NumChildren = 0;
	WaveHandle->GetNumChildren(NumChildren);

	for (uint32 Index = 0; Index < NumChildren; Index++)
	{
		TSharedPtr<IPropertyHandle> Child = WaveHandle->GetChildHandle(Index);
		if (Child.IsValid())
		{
			ChildrenBuilder.AddProperty(Child.ToSharedRef());
		}
	}*/
}

FName FWaveGroupBuilder::GetName() const
{
	return *FString::Printf(TEXT("Wave_%d"), WaveIndex);
}

bool FWaveGroupBuilder::RequiresTick() const
{
	return false;
}

bool FWaveGroupBuilder::InitiallyCollapsed() const
{
	return false;
}
