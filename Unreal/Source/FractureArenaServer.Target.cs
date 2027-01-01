using UnrealBuildTool;
public class FractureArenaServerTarget : TargetRules {
 public FractureArenaServerTarget(TargetInfo target) : base(target) {
  Type = TargetType.Server;
  DefaultBuildSettings = BuildSettingsVersion.Latest;
  ExtraModuleNames.Add("FractureArena");
 }
}
