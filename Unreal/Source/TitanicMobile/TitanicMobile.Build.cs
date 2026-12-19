using UnrealBuildTool;
using System.IO;

public class TitanicMobile : ModuleRules
{
    public TitanicMobile(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine", "InputCore" });
        string Ship = Path.GetFullPath(Path.Combine(ModuleDirectory, "..", "..", "BuildData"));
        PrivateIncludePaths.Add(Ship);
        ExternalDependencies.Add(Path.Combine(Ship,"ShipPlan.inl"));
    }
}
