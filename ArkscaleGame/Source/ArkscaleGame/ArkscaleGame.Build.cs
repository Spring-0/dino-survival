using UnrealBuildTool;

public class ArkscaleGame : ModuleRules
{
    public ArkscaleGame(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[]
        {
            "Core",
            "CoreUObject",
            "Engine",
            "InputCore",
            "EnhancedInput",
            "UMG",
            "SlateCore",
            "CommonUI",
            "GameplayTags"
        });
        PrivateDependencyModuleNames.Add("AssetRegistry");
    }
}
