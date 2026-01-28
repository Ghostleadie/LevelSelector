// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class LevelSelector : ModuleRules
{
	public LevelSelector(ReadOnlyTargetRules Target) : base(Target)
	{
		if (!Target.bBuildEditor)
		{
			throw new BuildException("LevelSelector is editor-only.");
		}
		
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;
			
		
		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"Projects",
				"InputCore",
				"EditorFramework",
				"UnrealEd",
				"ToolMenus",
				"CoreUObject",
				"Engine",
				"Slate",
				"SlateCore",
				"DeveloperSettings",
				"AssetRegistry",
				"LevelEditor",
			}
		);
	}
}
