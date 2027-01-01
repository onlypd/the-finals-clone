using UnrealBuildTool;
public class FractureArenaTarget : TargetRules {
 public FractureArenaTarget(TargetInfo target) : base(target) {
  Type = TargetType.Game;
  DefaultBuildSettings = BuildSettingsVersion.Latest;
  ExtraModuleNames.Add("FractureArena");
 }
}
