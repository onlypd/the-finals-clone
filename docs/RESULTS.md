# Godot 4.5.1 Windows prototype

Blender 5.3.1 opened Art/Solstice.blend with 55 meshes. Four GLBs imported and the exported client rendered the menu and rifle view on a GTX 1650 Ti using OpenGL compatibility mode. The installed temporary package passed its scripted headless Jolt run. The development run completed the breach in 165 ticks. The final exported two-client run cleared the drill in 171 first-client ticks and verified the damaged wall and deck on a late join. These are simulation counts, not FPS measurements.

The first late-join test reported an object leak on exit. After skipping historical effects during the initial snapshot, the repeated test completed without that warning. No physical LAN session, sustained load test, interactive installer shortcut or full match has been verified. The Godot build has two slots, no bots, classes or Vault Rush. The previous benchmark numbers below apply only to the archived C++ versions.
# Verification report

## Planning / 158a226
Nine design notes in docs. PowerShell inventory, Git and public reference review. No UE editor found on C or D, no Blender GUI located in standard installs. No engine benchmark possible. Reference review was limited to published text including video descriptions. Next gate was native simulation.

## Simulation / 8065f9f
arena.h, net.h and server.cpp built with GCC 16.2 (w64devkit). Assertions passed for rifle breach and traversal, mirrored independent deck failures, gravitational displacement, expiration and localhost replication. 3,000 accelerated updates with two UDP sockets (second connected at tick 31), 5,970 matching 588-byte replies in 143.23 ms on initial run and 212.38 ms on packaging run. Includes loopback and polling. No inference about render FPS, nine-player capacity or internet latency. Directed dependencies and ballistic fragments only. No load redistribution, secondary damage or dynamic rubble collision.

## Windows harness
game.cpp, Setup.cs, build.ps1 and dist built with GCC and Framework csc. Temporary installation and ten hidden OpenGL frames passed. Separately started dist/ArenaServer.exe and ran probe.cpp against its port with two loopback sockets. Both observed the opening after late join. To repeat on a fresh server run g++ -static -O2 probe.cpp -lws2_32 -o probe.exe then ./probe.exe. Stop the server after the probe.
No interactive playthrough, physical LAN test, installer shortcut test, GPU timing or signing. Geometry and HUD are procedural. No audio, class system, objective or production art. Next gate remains UE5 Phase 1 import, Chaos and replicated movement validation.

## Native harness v2
GCC 16.2 and Framework csc rebuild passed. Server tests verified rifle elimination, respawn, manual and empty-magazine reload, wall traversal, collapse and cleanup. Accelerated two-socket loopback took 125.72 ms over 3000 ticks with 5970 snapshots of 612 bytes. Separate server process passed probe.cpp. Setup verification extracted v2 and rendered ten hidden frames. Aim zoom and HUD were compiled but not interactively evaluated. No results here cover Unreal.

