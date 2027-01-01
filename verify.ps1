$ErrorActionPreference='Stop'
Set-Location $PSScriptRoot
if(Get-NetUDPEndpoint -LocalPort 39731 -ErrorAction SilentlyContinue){throw 'Stop your existing local test server first'}
$dir=New-Item -ItemType Directory -Path (Join-Path $env:TEMP ([guid]::NewGuid().ToString()))
$launched=@()
function Start-TestPeer($mode){
 $file=Join-Path $dir "$mode.log"
 $proc=Start-Process ./dist/FractureArena.exe -WindowStyle Hidden -ArgumentList "--headless --log-file `"$file`" -- --$mode" -PassThru
 $script:launched+=$proc
 return $proc
}
function Wait-EventText($mode,$message,$proc){
 $file=Join-Path $dir "$mode.log"
 for($i=0;$i -lt 120;$i++){
  if((Test-Path $file) -and (Select-String -Path $file -SimpleMatch $message -Quiet)){return}
  if($proc.HasExited){break}
  Start-Sleep -Milliseconds 200
 }
 throw "$mode did not report $message. See $dir"
}
try{
 $hostGame=Start-TestPeer server
 Wait-EventText server 'READY UDP' $hostGame
 $first=Start-TestPeer probe
 Wait-EventText probe 'DRILL CLEAR' $first
 $second=Start-TestPeer late
 Wait-EventText late 'PASS late join' $second
 if(!$second.WaitForExit(5000) -or $second.ExitCode -ne 0){throw 'Late join failed'}
}finally{
 foreach($p in $launched){if(!$p.HasExited){Stop-Process -Id $p.Id}}
 Get-Content "$dir/*.log" | Select-Object -Last 25
}
if(Select-String -Path "$dir/*.log" -Pattern "ERROR|FAIL" -Quiet){throw 'Runtime errors'}

