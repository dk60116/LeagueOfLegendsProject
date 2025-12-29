// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class ProjectL_5 : ModuleRules
{
	public ProjectL_5(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[] 
		{ 
			"Core",
			"CoreUObject", 
			"Engine",
			"InputCore",
			"EnhancedInput", 
			"AIModule",
			"Niagara",
            "GameplayTasks",
            "NavigationSystem",
			"UMG"
		});

		PrivateDependencyModuleNames.AddRange
		(
			new string[] 
			{
				"Slate",
				"SlateCore",
				"RenderCore",
				"RHI",
				"Projects",
			}
		);

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });
		
		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
