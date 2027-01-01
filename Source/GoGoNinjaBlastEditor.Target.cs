using UnrealBuildTool;

public class GoGoNinjaBlastEditorTarget : TargetRules
{
    public GoGoNinjaBlastEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;
        ExtraModuleNames.Add("GoGoNinjaBlast");
    }
}
