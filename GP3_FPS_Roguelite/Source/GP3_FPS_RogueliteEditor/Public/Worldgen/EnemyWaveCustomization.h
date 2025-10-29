#pragma once

#include "CoreMinimal.h"
#include "IDetailCustomization.h"
#include "Worldgen/WaveEnemyType.h"
#include "IPropertyTypeCustomization.h"
#include "PropertyHandle.h"

class FEnemyWaveCustomization : public IDetailCustomization
{
public:
	FEnemyWaveCustomization() = default;

	// Factory method
	//static TSharedRef<IPropertyTypeCustomization> MakeInstance();
	static TSharedRef<IDetailCustomization> MakeInstance();
	
	// Called to customize the header (top row)
	/*virtual void CustomizeHeader(TSharedRef<IPropertyHandle> StructPropertyHandle,
		class FDetailWidgetRow& HeaderRow,
		IPropertyTypeCustomizationUtils& CustomizationUtils) override;

	// Called to customize the children (nested rows)
	virtual void CustomizeChildren(TSharedRef<IPropertyHandle> StructPropertyHandle,
		class IDetailChildrenBuilder& ChildBuilder,
		IPropertyTypeCustomizationUtils& CustomizationUtils) override;*/

	virtual void CustomizeDetails(IDetailLayoutBuilder& DetailBuilder) override;
	
private:
	TSharedPtr<IPropertyHandle> EnemyHandle;
	
	//static constexpr int32 NumberOfEnemies = static_cast<int32>(EEnemyType::Count);
	//const int32 NumberOfWaves = 3;
};
