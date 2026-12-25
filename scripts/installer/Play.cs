using System;
using System.Diagnostics;
using System.IO;
using System.Windows.Forms;

internal static class Play
{
    [STAThread]
    static int Main(string[] args)
    {
        try
        {
            string root=AppDomain.CurrentDomain.BaseDirectory;
            if (!File.Exists(Path.Combine(root,"run_tmnt2.bat")))
                throw new FileNotFoundException("Keep TMNT2.exe in the installed folder beside run_tmnt2.bat.");

            // Keep the update, QHD and LAN logic in the existing launcher. The command
            // is constant even when the install path contains spaces or shell characters.
            bool safe=args.Length==1 && args[0]=="--safe";
            var start=new ProcessStartInfo(Path.Combine(Environment.SystemDirectory,"cmd.exe"),
                @"/d /c .\run_tmnt2.bat"+(safe?" safe":"")) { WorkingDirectory=root, UseShellExecute=false };
            start.EnvironmentVariables.Remove("TMNT2_INSTALL_ROOT");
            using (var child=Process.Start(start))
            {
                child.WaitForExit();
                if (child.ExitCode!=0)
                    MessageBox.Show("The game stopped during startup. Check Windows Security > Protection history and game\\tmnt2_debug.log. For display problems, try run_tmnt2.bat safe.\r\nExit code "+child.ExitCode,
                        "TMNT 2",MessageBoxButtons.OK,MessageBoxIcon.Warning);
                return child.ExitCode;
            }
        }
        catch (Exception e)
        {
            MessageBox.Show(e.Message,"TMNT 2",MessageBoxButtons.OK,MessageBoxIcon.Error);
            return 1;
        }
    }
}
