param([Parameter(Mandatory)][string]$EngineRoot,[switch]$Launch)
$ErrorActionPreference = 'Stop'
$project = Join-Path $PSScriptRoot 'FractureArena.uproject'
$build = Join-Path $EngineRoot 'Engine/Build/BatchFiles/Build.bat'
$editor = Join-Path $EngineRoot 'Engine/Binaries/Win64/UnrealEditor.exe'
if (!(Test-Path $build) -or !(Test-Path $editor)) { throw "Unreal Editor and build tools missing under $EngineRoot" }
& $build FractureArenaEditor Win64 Development "-Project=$project" -WaitMutex
if ($LASTEXITCODE) { throw "Editor build failed ($LASTEXITCODE)" }
if ($Launch) { & $editor $project /Engine/Maps/Entry -game -windowed -ResX=1280 -ResY=720 -log }
