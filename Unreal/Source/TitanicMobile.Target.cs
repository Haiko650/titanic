using UnrealBuildTool;

public class TitanicMobileTarget : TargetRules
{
    public TitanicMobileTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("TitanicMobile");
    }
}
