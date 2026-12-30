using UnrealBuildTool;
public class DawnSignalStarter : ModuleRules {
 public DawnSignalStarter(ReadOnlyTargetRules Target) : base(Target) {
    PCHUsage=PCHUsageMode.UseExplicitOrSharedPCHs;
    PublicDependencyModuleNames.AddRange(new string[]{"Core","CoreUObject","Engine","InputCore"});
 }
}
