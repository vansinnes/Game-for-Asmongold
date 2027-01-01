using UnrealBuildTool;

public class GoGoNinjaBlast : ModuleRules
{
    public GoGoNinjaBlast(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine", "InputCore" });
    }
}
