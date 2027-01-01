using System;
using System.IO;
using System.Reflection;
using System.Windows.Forms;
class Setup {
 [STAThread] static int Main(string[] args){
  bool test=args.Length==1 && args[0]=="--verify";
  string dir=test?Path.Combine(Path.GetTempPath(),Guid.NewGuid().ToString()):Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData),"FractureArenaGodot");
  try{
   if(!test && MessageBox.Show("Install or update Fracture Arena (prototype) and ArenaServer in "+dir+" and create a desktop shortcut?", "Fracture Arena Setup",MessageBoxButtons.OKCancel)!=DialogResult.OK)return 0;
   Directory.CreateDirectory(dir);
   foreach(string name in new[]{"FractureArena.exe","ArenaServer.exe","README.md","Godot-LICENSE.txt","Godot-COPYRIGHT.txt"}){
    using(Stream src=Assembly.GetExecutingAssembly().GetManifestResourceStream(name))
    using(Stream dest=File.Create(Path.Combine(dir,name))){if(name=="FractureArena.exe"){using(var gz=new System.IO.Compression.GZipStream(src,System.IO.Compression.CompressionMode.Decompress))gz.CopyTo(dest);}else src.CopyTo(dest);}
   }
   if(test){
    var p=System.Diagnostics.Process.Start(Path.Combine(dir,"FractureArena.exe"),"--headless -- --smoke");
    if(!p.WaitForExit(45000)){p.Kill();return 8;}
    foreach(string name in new[]{"FractureArena.exe","ArenaServer.exe","README.md","Godot-LICENSE.txt","Godot-COPYRIGHT.txt"})File.Delete(Path.Combine(dir,name));
    Directory.Delete(dir);return p.ExitCode;
   }
   dynamic shell=Activator.CreateInstance(Type.GetTypeFromProgID("WScript.Shell"));
   dynamic link=shell.CreateShortcut(Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.DesktopDirectory),"Fracture Arena.lnk"));
   link.TargetPath=Path.Combine(dir,"FractureArena.exe");link.WorkingDirectory=dir;link.Save();
   MessageBox.Show("Installed. Open Fracture Arena on your desktop. Press Enter for training.");
   return 0;
  }catch(Exception e){if(!test)MessageBox.Show(e.Message);return 1;}
 }
}

