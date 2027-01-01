using System;
using System.IO;
using System.Diagnostics;
class Server {
 static int Main(){
  var game=Path.Combine(AppDomain.CurrentDomain.BaseDirectory,"FractureArena.exe");
  if(!File.Exists(game)){Console.Error.WriteLine("Place ArenaServer.exe beside FractureArena.exe.");return 2;}
  var start=new ProcessStartInfo(game,"--headless -- --server"){UseShellExecute=false};
  using(var p=Process.Start(start)){
   Console.WriteLine("Fracture Arena / UDP 39731 / Ctrl+C to stop");
   Console.CancelKeyPress+=(s,e)=>{e.Cancel=true;if(!p.HasExited)p.Kill();};
   p.WaitForExit();
   return p.ExitCode;
  }
 }
}
