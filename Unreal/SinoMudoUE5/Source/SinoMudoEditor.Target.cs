using UnrealBuildTool;
using System.Collections.Generic;

public class SinoMudoEditorTarget : TargetRules
{
    public SinoMudoEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
        ExtraModuleNames.Add("SinoMudo");
    }
}
