// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class RogueRigs : ModuleRules
{
	public RogueRigs(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"NavigationSystem",
			"UMG",
			"Slate",
			"GameplayAbilities",
			"GameplayTags",
			"GameplayTasks"
		});

		PrivateDependencyModuleNames.AddRange(new string[] {
			"Json",
			"Niagara",
			"JsonUtilities",
			// URRBlobShadowSettings (task-472-01): global actor shadow multipliers in Project Settings.
			"DeveloperSettings",
			// URRButtonHoverSubsystem (task-485-01): copies and edits the button style (FButtonStyle, FSlateBrush).
			"SlateCore"
		});

		PublicIncludePaths.AddRange(new string[] {
			"RogueRigs"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
