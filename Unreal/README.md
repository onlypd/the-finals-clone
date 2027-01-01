# Unreal Phase 1 source port

Uncompiled and unverified. Target UE 5.8 Windows x64 with a compatible MSVC toolchain and Windows SDK. From repository root run

    ./Unreal/BuildLab.ps1 -EngineRoot 'D:\Epic Games\UE_5.8' -Launch

The default mode spawns a floor, two starts, stairs, panels, supports, decks and roofs on Entry. WASD, mouse, Space and individual left clicks use legacy input bindings. Server traces apply damage to panels and supports. A broken support releases dependent meshes as rigid bodies with six-second lifetimes. This first pass does not use Geometry Collections. Validate actor scale, floor collision, lighting, input, rigid-body replication and late joins in two-player PIE before packaging. The server target requires a server-capable engine build. The sibling dist folder contains only the standalone Win32 harness.
