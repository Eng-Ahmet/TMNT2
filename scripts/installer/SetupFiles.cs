using System;
using System.Collections.Generic;
using System.IO;
using System.Reflection;
using System.Text;

// Writable settings and optional retail movies vary between PCs.
internal static class SetupFiles
{
    internal const string Config="game/TMNT2.ini";
    internal const long MovieLimit=2L*1024*1024*1024;
    internal static readonly string[] Movies={
        "game/TMNT2V00.DAT","game/TMNT2V01.DAT","game/TMNT2V02.DAT",
        "game/TMNT2V03.DAT","game/TMNT2V04.DAT","game/TMNT2V05.DAT"
    };
    internal static bool IsMovie(string name)
    {
        return Array.Exists(Movies,key=>key.Equals(name,StringComparison.OrdinalIgnoreCase));
    }

    internal static void WriteConfig(string stage,List<string> created)
    {
        string path=Path.Combine(stage,Config);
        Directory.CreateDirectory(Path.GetDirectoryName(path));
        using (var output=new FileStream(path,FileMode.CreateNew,FileAccess.Write))
        {
            created.Add(path);
            byte[] data=Encoding.ASCII.GetBytes("[SCREEN]\r\nWIDTH=2560\r\nHEIGHT=1440\r\nDEPTH=32\r\n");
            output.Write(data,0,data.Length);
        }
    }

    internal static void InstallLaunchers(string stage,List<string> created)
    {
        string path=Path.Combine(stage,"TMNT2.exe");
        using (var src=Assembly.GetExecutingAssembly().GetManifestResourceStream("Launcher"))
        using (var output=new FileStream(path,FileMode.CreateNew,FileAccess.Write))
        {
            created.Add(path);
            src.CopyTo(output);
        }
        string hd=Path.Combine(stage,@"game\TMNT2_HD.exe");
        Directory.CreateDirectory(Path.GetDirectoryName(hd));
        File.Copy(Path.Combine(stage,@"bin\win\d3d9\release\TMNT2.exe"),hd,false);
        created.Add(hd);
    }
}
