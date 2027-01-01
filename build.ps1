param([string]$Godot="$env:LOCALAPPDATA\Programs\Godot-4.5.1\Godot_v4.5.1-stable_win64_console.exe")
$ErrorActionPreference='Stop'
Set-Location $PSScriptRoot
New-Item -ItemType Directory -Force dist | Out-Null
& $Godot --headless --path game --import
if($LASTEXITCODE){throw 'Godot import failed'}
& $Godot --headless --path game --export-release 'Windows Desktop' ../dist/FractureArena.exe
if($LASTEXITCODE){throw 'Godot export failed'}
$csc="$env:WINDIR\Microsoft.NET\Framework64\v4.0.30319\csc.exe"
& $csc /nologo /target:exe /out:dist\ArenaServer.exe Server.cs
if($LASTEXITCODE){throw 'Server launcher'}
$archive=Join-Path $env:TEMP ("Fracture-"+[guid]::NewGuid()+".gz")
try {
 $src=[IO.File]::OpenRead((Resolve-Path dist/FractureArena.exe))
 $zip=[IO.Compression.GZipStream]::new([IO.File]::Create($archive),[IO.Compression.CompressionMode]::Compress)
 try {$src.CopyTo($zip)}finally{$zip.Dispose();$src.Dispose()}
 & $csc /nologo /target:winexe /out:dist\FractureArenaSetup.exe "/resource:$archive,FractureArena.exe" /resource:dist\ArenaServer.exe,ArenaServer.exe /resource:README.md,README.md /resource:game\Godot-LICENSE.txt,Godot-LICENSE.txt /resource:game\Godot-COPYRIGHT.txt,Godot-COPYRIGHT.txt Setup.cs
 if($LASTEXITCODE){throw 'Installer build failed'}
} finally {if(Test-Path -LiteralPath $archive){Remove-Item -LiteralPath $archive}}
if((Start-Process ./dist/FractureArenaSetup.exe -ArgumentList --verify -PassThru -Wait -WindowStyle Hidden).ExitCode){throw 'Installer drill failed'}
Write-Host 'PASS extracted Godot training drill'
./verify.ps1
