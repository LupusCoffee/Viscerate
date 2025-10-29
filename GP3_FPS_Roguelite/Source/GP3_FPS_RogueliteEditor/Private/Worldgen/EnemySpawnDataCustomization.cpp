#include "Worldgen/EnemySpawnDataCustomization.h"
#include "Worldgen/SectorManager.h"
#include "DetailLayoutBuilder.h"
#include "DetailCategoryBuilder.h"
#include "DetailWidgetRow.h"
#include "IDetailChildrenBuilder.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/SBoxPanel.h"
#include "Worldgen/WaveGroupBuilder.h"

TSharedRef<IPropertyTypeCustomization> FEnemySpawnDataCustomization::MakeInstance()
{
    //return MakeShareable(new FEnemySpawnDataCustomization);
    return MakeShared<FEnemySpawnDataCustomization>();
}

void FEnemySpawnDataCustomization::CustomizeHeader(TSharedRef<IPropertyHandle> PropertyHandle,
    FDetailWidgetRow& HeaderRow, IPropertyTypeCustomizationUtils& CustomizationUtils)
{
    // Optionally customize the struct header (or just leave default)
    HeaderRow.NameContent()[PropertyHandle->CreatePropertyNameWidget()].ValueContent()[PropertyHandle->CreatePropertyValueWidget()];
}

void FEnemySpawnDataCustomization::CustomizeChildren(TSharedRef<IPropertyHandle> PropertyHandle,
    IDetailChildrenBuilder& ChildBuilder, IPropertyTypeCustomizationUtils& CustomizationUtils)
{
    /*TSharedPtr<IPropertyHandle> WavesHandle = PropertyHandle->GetChildHandle(GET_MEMBER_NAME_CHECKED(FSectorEnemySpawnData, Waves));
    if (!WavesHandle.IsValid())
    {
        return;
    }
    
    //WavesHandle->MarkHiddenByCustomization();
    
    for (int Index = 0; Index < NumberOfWaves; Index++)
    {
        TSharedPtr<IPropertyHandle> WaveHandle = WavesHandle->GetChildHandle(Index);
        if (!WaveHandle.IsValid())
            continue;

        ChildBuilder.AddCustomBuilder(MakeShared<FWaveGroupBuilder>(WaveHandle.ToSharedRef(), Index));
    }
    
    
    /*if (!WavesHandle.IsValid())
    {
        return;
    }

    // Hide the default array property widget to prevent add/remove
    WavesHandle->MarkHiddenByCustomization();

    // Get number of waves — you can get this dynamically if needed
    uint32 NumWaves = 0;
    WavesHandle->GetNumChildren(NumWaves);

    for (uint32 Index = 0; Index < NumWaves; Index++)
    {
        TSharedPtr<IPropertyHandle> WaveHandle = WavesHandle->GetChildHandle(Index);
        if (WaveHandle.IsValid())
        {
            ChildBuilder.AddProperty(WaveHandle.ToSharedRef());
        }
    }*/
}

/*void FEnemySpawnDataCustomization::CustomizeDetails(IDetailLayoutBuilder& DetailBuilder)
{
    IDetailCategoryBuilder& Category = DetailBuilder.EditCategory("Enemy Spawn Configuration");

    WavesHandle = DetailBuilder.GetProperty(GET_MEMBER_NAME_CHECKED(FSectorEnemySpawnData, Waves));

    //Prevent adding/removing elements in the Editor
    WavesHandle->MarkHiddenByCustomization();

    //Display existing elements
    for (int32 i = 0; i < NumberOfEnemies; ++i)
    {
        FDetailWidgetRow& Row = Category.AddCustomRow(FText::FromString(FString::Printf(TEXT("Wave %d"), i + 1)));
        Row.NameContent()
        [
            SNew(STextBlock).Text(FText::FromString(FString::Printf(TEXT("Wave %d"), i + 1)))
        ]
        .ValueContent()
        [
            SNew(SButton).OnClicked_Lambda([this, i]()
            {
                // Handle button click (e.g., modify FEnemyWave at index i)
                return FReply::Handled();
            })
            [
                SNew(STextBlock).Text(FText::FromString(TEXT("Edit Wave")))
            ]
        ];
    }
}*/
