// Copyright Epic Games, Inc. All Rights Reserved.
// Use of this file is governed by the Unreal Engine End User License Agreement in LICENSE.txt (https://www.unrealengine.com/eula), unless a custom license from Epic governs your use.

using UnrealBuildTool;

public class droguel59 : ModuleRules
{
	public droguel59(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate",
			"SlateCore"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"droguel59",
			"droguel59/Droguel",
			"droguel59/Droguel/Menu",
			"droguel59/Variant_Platforming",
			"droguel59/Variant_Platforming/Animation",
			"droguel59/Variant_Combat",
			"droguel59/Variant_Combat/AI",
			"droguel59/Variant_Combat/Animation",
			"droguel59/Variant_Combat/Gameplay",
			"droguel59/Variant_Combat/Interfaces",
			"droguel59/Variant_Combat/UI",
			"droguel59/Variant_SideScrolling",
			"droguel59/Variant_SideScrolling/AI",
			"droguel59/Variant_SideScrolling/Gameplay",
			"droguel59/Variant_SideScrolling/Interfaces",
			"droguel59/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
