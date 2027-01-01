$ErrorActionPreference='Stop'
Set-Location $PSScriptRoot
New-Item -ItemType Directory -Force dist | Out-Null
g++ -std=c++17 -static -O2 -s -mwindows game.cpp -lopengl32 -lgdi32 -lws2_32 -o dist/FractureArena.exe
if($LASTEXITCODE){throw 'client build'}
g++ -std=c++17 -static -O2 -s server.cpp -lws2_32 -o dist/ArenaServer.exe
if($LASTEXITCODE){throw 'server build'}
./dist/ArenaServer.exe --test
if($LASTEXITCODE){throw 'simulation'}
& "$env:WINDIR\Microsoft.NET\Framework64\v4.0.30319\csc.exe" /nologo /target:winexe /out:dist\FractureArenaSetup.exe /resource:dist\FractureArena.exe,FractureArena.exe /resource:dist\ArenaServer.exe,ArenaServer.exe /resource:README.md,README.md Setup.cs
if($LASTEXITCODE){throw 'setup build'}
if((Start-Process ./dist/FractureArenaSetup.exe -ArgumentList --verify -PassThru -Wait -WindowStyle Hidden).ExitCode){throw 'package smoke'}
Write-Host 'Package extraction and ten hidden OpenGL frames passed'
