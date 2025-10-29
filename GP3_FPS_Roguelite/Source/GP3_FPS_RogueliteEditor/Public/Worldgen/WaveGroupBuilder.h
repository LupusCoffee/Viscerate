#pragma once

#include "IDetailCustomNodeBuilder.h"
#include "IPropertyTypeCustomization.h"
#include "PropertyHandle.h"
#include "Widgets/Text/STextBlock.h"

class FWaveGroupBuilder : public IDetailCustomNodeBuilder, public TSharedFromThis<FWaveGroupBuilder>
{
public:
	FWaveGroupBuilder(TSharedRef<IPropertyHandle> InWaveHandle, int32 InWaveIndex);

	virtual void GenerateHeaderRowContent(FDetailWidgetRow& NodeRow) override;
	virtual void GenerateChildContent(IDetailChildrenBuilder& ChildrenBuilder) override;
	virtual FName GetName() const override;
	virtual bool RequiresTick() const override;
	//virtual void Tick(float DeltaTime, float Alpha) override;
	virtual bool InitiallyCollapsed() const override;

private:
	TSharedRef<IPropertyHandle> WaveHandle;
	int32 WaveIndex;
};
