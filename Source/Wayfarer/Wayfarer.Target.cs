// Copyright (c) Wayfarer. Packaged game client target.

using UnrealBuildTool;
using System.Collections.Generic;

public class WayfarerTarget : TargetRules
{
	public WayfarerTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("Wayfarer");
	}
}
