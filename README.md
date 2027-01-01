# Fracture Arena / Solstice Pavilion

Playable Windows x64 destruction prototype built with Blender 5.3.1, Godot 4.5.1, Jolt and ENet. The active project is game/project.godot. The previous C++ prototype and unfinished Unreal experiment are archived at commit 32f65f7.

## Play
Run dist/FractureArenaSetup.exe for a per-user installation or launch dist/FractureArena.exe directly. Both are unsigned. Setup requires .NET Framework 4.x and installs into %LOCALAPPDATA%/FractureArenaGodot. To uninstall remove that folder and the Fracture Arena desktop shortcut.

Press Enter for the timed drill. Shoot the mint diamond three times, walk through the opening, then fire nine times at the orange pillar. The adjoining wing stays up. F5 resets solo training. Move with WASD, sprint with Shift, jump with Space, aim with right mouse, shoot with left mouse and reload with R. Esc returns to menu or quits from menu.

## Two players on a trusted LAN
Run .\dist\ArenaServer.exe next to FractureArena.exe, or run .\dist\FractureArena.exe --headless -- --server. Use Ctrl+C to stop the server. Press J on the host PC to connect. On another computer run .\dist\FractureArena.exe -- --join 192.168.1.20 with the host IPv4 substituted. Requires UDP 39731. Keep this unauthenticated prototype off the public internet. Two clients on one machine also work. Restart the server to rebuild the map. Four hits eliminate a player. Respawn is immediate.

## Build and test
Install Godot 4.5.1 standard and matching Windows x86_64 release template under %APPDATA%/Godot/export_templates/4.5.1.stable. From the repo root in PowerShell run ./build.ps1 -Godot 'C:\path\to\Godot_v4.5.1-stable_win64_console.exe'. The build invokes Framework64 csc, verifies a temporary install and runs ./verify.ps1. Run .\dist\FractureArena.exe -- --preview to save menu.png and range.png in %APPDATA%/Godot/app_userdata/Fracture Arena. Rebuild the source art with blender --background --python-exit-code 1 --python kit.py. See docs/RESULTS.md for limitations.

Godot and third-party notices are included in game/Godot-LICENSE.txt and game/Godot-COPYRIGHT.txt and installed alongside the game.
