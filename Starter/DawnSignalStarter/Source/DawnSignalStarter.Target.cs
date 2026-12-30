using UnrealBuildTool;
public class DawnSignalStarterTarget : TargetRules {
 public DawnSignalStarterTarget(TargetInfo Target) : base(Target) {
    Type=TargetType.Game;
    DefaultBuildSettings=BuildSettingsVersion.V8;
    IncludeOrderVersion=EngineIncludeOrderVersion.Unreal5_9;
    ExtraModuleNames.Add("DawnSignalStarter");
 }
}
