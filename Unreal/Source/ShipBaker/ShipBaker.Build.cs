using UnrealBuildTool;

public class ShipBaker : ModuleRules
{
    public ShipBaker(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PrivateDependencyModuleNames.AddRange(new[] {
            "Core", "CoreUObject", "Engine", "UnrealEd", "AssetRegistry", "MaterialEditor",
            "MeshDescription", "StaticMeshDescription", "RenderCore", "RHI"
        });
    }
}
