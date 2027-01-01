using UnrealBuildTool;

public class GoGoNinjaBlastTarget : TargetRules
{
    public GoGoNinjaBlastTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;
        ExtraModuleNames.Add("GoGoNinjaBlast");
    }
}
