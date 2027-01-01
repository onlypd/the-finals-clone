# FRACTURE ARENA / Breach Lab
Experimental native Windows x64 Phase 1 harness. This is a two-player structural combat sandbox. No Unreal runtime, Chaos, objectives, bots, matchmaking or full match loop yet.

## Play
Run dist\FractureArena.exe or install with dist\FractureArenaSetup.exe. The per-user installer requires .NET Framework and writes to %LOCALAPPDATA%\FractureArenaLab. Remove that folder and the Fracture Arena Lab desktop shortcut to uninstall. Binaries are unsigned.

Enter starts a timed solo drill. Shoot the mint panel, walk through its opening, then shoot the marked pillar. F5 restarts the clock and restores the structure. Move with WASD, sprint with Shift, jump with Space, look with mouse and hold left button to fire. Right mouse zooms. R reloads. F5 rebuilds the offline arena. Escape returns to menu or quits from menu.
Shoot a pale panel three times and walk through. Shoot an orange column nine times to drop its half of the upper structure. Side stairs reach the upper floor. Falling fragments are visual only. Each magazine holds 24 rounds with unlimited reserves. Use matching client and server binaries.

## Trusted LAN only
Run .\dist\ArenaServer.exe on one host. Run .\dist\FractureArena.exe and press J on that PC. On the second PC launch .\dist\FractureArena.exe 192.168.1.20 replacing that example with the host IPv4. Or run two local copies and press J in each. UDP 39731 must be reachable on the private network. Do not expose this unauthenticated test service to the internet. First two sender endpoints occupy slots. Wait three seconds after disconnect. Restart clients when restarting server. Ctrl+C stops server. Four hits respawn an opponent. No prediction, lag compensation or host discovery.

## Build from repository root
Use Windows x64 PowerShell, w64devkit 2.12.1 bin on PATH and .NET Framework 4.x compiler.
Run ./build.ps1 to rebuild dist and run tests. To repeat individually run ./dist/ArenaServer.exe --test and Start-Process ./dist/FractureArenaSetup.exe -ArgumentList --verify -Wait -PassThru (expect ExitCode 0). Verification plays a 200-frame hidden training run in a temporary folder and skips shortcut creation.


## Unreal port
See [Unreal setup](Unreal/README.md) for the separate uncompiled project. The Windows packages above use the standalone harness.
