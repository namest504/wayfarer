// Copyright (c) Wayfarer. Dedicated server target.
// Build:  ./Engine/Build/BatchFiles/RunUAT.sh BuildCookRun -project=Wayfarer.uproject
//           -platform=Linux -server -serverconfig=Development -noclient -cook -stage
// The dedicated server is headless (no rendering) — ideal for running on a k8s cluster.

using UnrealBuildTool;
using System.Collections.Generic;

public class WayfarerServerTarget : TargetRules
{
	public WayfarerServerTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Server;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("Wayfarer");
	}
}
