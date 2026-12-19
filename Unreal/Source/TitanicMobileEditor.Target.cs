using UnrealBuildTool;

public class TitanicMobileEditorTarget : TargetRules
{
    public TitanicMobileEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("TitanicMobile");
        ExtraModuleNames.Add("ShipBaker");
    }
}
