// Copyright (c) Wayfarer. Build rules for the primary game module.

using UnrealBuildTool;

public class Wayfarer : ModuleRules
{
	public Wayfarer(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			// Networking / online — co-op is a first-class concern from day one.
			"OnlineSubsystem",
			"OnlineSubsystemUtils"
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			// Added as systems land: "UMG", "Slate", "SlateCore", "GameplayTags"
		});
	}
}
