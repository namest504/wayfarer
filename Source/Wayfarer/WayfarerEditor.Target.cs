// Copyright (c) Wayfarer. Editor target.

using UnrealBuildTool;
using System.Collections.Generic;

public class WayfarerEditorTarget : TargetRules
{
	public WayfarerEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("Wayfarer");
	}
}
