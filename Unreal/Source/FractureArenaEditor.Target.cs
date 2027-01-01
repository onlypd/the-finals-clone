using UnrealBuildTool;
public class FractureArenaEditorTarget : TargetRules {
 public FractureArenaEditorTarget(TargetInfo target) : base(target) {
  Type = TargetType.Editor;
  DefaultBuildSettings = BuildSettingsVersion.Latest;
  ExtraModuleNames.Add("FractureArena");
 }
}
