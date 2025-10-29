#pragma once

#include "CoreMinimal.h"
//#include "IDetailCustomization.h"
#include "Worldgen/WaveEnemyType.h"
#include "IPropertyTypeCustomization.h"
#include "PropertyHandle.h"

//class FEnemySpawnDataCustomization : public IDetailCustomization
class FEnemySpawnDataCustomization : public IPropertyTypeCustomization
{
public:
	FEnemySpawnDataCustomization() = default;
    //static TSharedRef<IDetailCustomization> MakeInstance();
	static TSharedRef<IPropertyTypeCustomization> MakeInstance();

    //virtual void CustomizeDetails(IDetailLayoutBuilder& DetailBuilder) override;
	virtual void CustomizeHeader(TSharedRef<IPropertyHandle> PropertyHandle, FDetailWidgetRow& HeaderRow,
		IPropertyTypeCustomizationUtils& CustomizationUtils) override;
	virtual void CustomizeChildren(TSharedRef<IPropertyHandle> PropertyHandle, IDetailChildrenBuilder& ChildBuilder,
		IPropertyTypeCustomizationUtils& CustomizationUtils) override;

private:
	//static constexpr int32 NumberOfEnemies = static_cast<int32>(EEnemyType::Count);
	const int32 NumberOfWaves = 3;
};