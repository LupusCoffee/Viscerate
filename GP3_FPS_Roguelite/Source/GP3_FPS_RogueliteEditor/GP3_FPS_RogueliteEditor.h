#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

class FGP3_FPS_RogueliteEditor : public IModuleInterface
{
public:
    virtual void StartupModule() override;
    virtual void ShutdownModule() override;
};