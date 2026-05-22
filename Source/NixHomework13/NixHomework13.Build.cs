// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class NixHomework13 : ModuleRules
{
	public NixHomework13(ReadOnlyTargetRules Target) : base(Target)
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
            "OnlineSubsystem",
            "OnlineSubsystemUtils",
        });

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"NixHomework13",
			"NixHomework13/Variant_Horror",
			"NixHomework13/Variant_Horror/UI",
			"NixHomework13/Variant_Shooter",
			"NixHomework13/Variant_Shooter/AI",
			"NixHomework13/Variant_Shooter/UI",
			"NixHomework13/Variant_Shooter/Weapons"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
