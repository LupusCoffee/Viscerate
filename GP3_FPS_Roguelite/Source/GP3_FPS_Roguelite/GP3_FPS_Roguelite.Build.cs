// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class GP3_FPS_Roguelite : ModuleRules
{
	public GP3_FPS_Roguelite(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "GameplayTags", "EnhancedInput", "UMG", "AIModule", "AkAudio", "SlateCore", "Slate", "Niagara"});
		
		if (Target.Type == TargetType.Editor)
			PrivateDependencyModuleNames.AddRange(new string[] { "UnrealEd", "UMGEditor", "Blutility" });
	}
}
