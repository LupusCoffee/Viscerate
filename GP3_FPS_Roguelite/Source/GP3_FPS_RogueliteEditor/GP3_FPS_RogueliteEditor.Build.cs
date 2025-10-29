// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class GP3_FPS_RogueliteEditor : ModuleRules
{
    public GP3_FPS_RogueliteEditor(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PrivateDependencyModuleNames.AddRange(new string[] {
            "Core",
            "CoreUObject",
            "Engine",
            "UnrealEd",
			"Slate",
			"SlateCore",
			"EditorStyle",
            "PropertyEditor",
            "GP3_FPS_Roguelite",
			"GameplayTags"
        });

        PublicIncludePaths.AddRange(new string[] {
            "GP3_FPS_RogueliteEditor/Public"
        });

        PrivateIncludePaths.AddRange(new string[] {
            "GP3_FPS_RogueliteEditor/Private"
        });
    }
}
