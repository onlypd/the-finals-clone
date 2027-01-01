using UnrealBuildTool;
public class FractureArena : ModuleRules {
 public FractureArena(ReadOnlyTargetRules target) : base(target) {
  PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
  PublicDependencyModuleNames.AddRange(new[]{"Core","CoreUObject","Engine","InputCore"});
 }
}
