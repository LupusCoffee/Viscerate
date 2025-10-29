#include "GP3_FPS_RogueliteEditor.h"
#include "Modules/ModuleManager.h"
#include "PropertyEditorModule.h"
#include "Worldgen/EnemyWaveCustomization.h"
#include "Worldgen/EnemySpawnDataCustomization.h"

IMPLEMENT_MODULE(FGP3_FPS_RogueliteEditor, GP3_FPS_RogueliteEditor)

void FGP3_FPS_RogueliteEditor::StartupModule()
{
    FPropertyEditorModule& PropertyEditorModule = FModuleManager::LoadModuleChecked<FPropertyEditorModule>("PropertyEditor");
    PropertyEditorModule.RegisterCustomClassLayout("SectorManager", FOnGetDetailCustomizationInstance::CreateStatic(&FEnemyWaveCustomization::MakeInstance));
    /*PropertyEditorModule.RegisterCustomPropertyTypeLayout(
            "EnemyWave", // Must match the USTRUCT name exactly
            FOnGetPropertyTypeCustomizationInstance::CreateStatic(&FEnemyWaveCustomization::MakeInstance));*/
}

void FGP3_FPS_RogueliteEditor::ShutdownModule()
{
    /*if (FModuleManager::Get().IsModuleLoaded("PropertyEditor"))
    {
        FPropertyEditorModule& PropertyEditorModule = FModuleManager::GetModuleChecked<FPropertyEditorModule>("PropertyEditor");

        PropertyEditorModule.UnregisterCustomPropertyTypeLayout("SectorEnemySpawnData");
    }*/
}