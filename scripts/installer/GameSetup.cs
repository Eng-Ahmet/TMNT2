// Optional per-user setup. The extracted directory also runs as-is.
using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Diagnostics;
using System.Drawing;
using System.IO;
using System.Reflection;
using System.Security.Cryptography;
using System.Windows.Forms;

internal sealed class GameSetup : Form
{
    static string T(string en,string ar) { return EditionBrand.T(en,ar); }
    static readonly string Source = AppDomain.CurrentDomain.BaseDirectory;
    static readonly string TitleText = "TMNT 2  •  Battle Nexus";
    readonly TextBox folder = new TextBox();
    readonly CheckBox links = new CheckBox();
    readonly Label status = new Label();
    readonly ProgressBar bar = new ProgressBar();
    readonly BackgroundWorker job = new BackgroundWorker();
    readonly Panel options = new Panel();
    readonly Button install = new Button();
    string installed;

    static Dictionary<string,string> ReadManifest()
    {
        var entries = new Dictionary<string,string>(StringComparer.OrdinalIgnoreCase);
        using (var stream = Assembly.GetExecutingAssembly().GetManifestResourceStream("Payload"))
        using (var reader = new StreamReader(stream))
        {
            string row;
            while ((row=reader.ReadLine()) != null)
            {
                string name = row.Substring(66).Replace('/','\\');
                if (Path.IsPathRooted(name) || name.Contains("..") || name.Contains(":"))
                    throw new InvalidDataException(name);
                entries.Add(name, row.Substring(0,64));
            }
        }
        if (!entries.ContainsKey("game\\TMNT.DAT") || !entries.ContainsKey("run_tmnt2.bat"))
            throw new InvalidDataException(T("Missing package files.","ملفات الحزمة ناقصة."));
        return entries;
    }

    static void Check(string root, string name, string hash)
    {
        using (var algorithm = SHA256.Create())
        using (var file = File.OpenRead(Path.Combine(root,name)))
            if (BitConverter.ToString(algorithm.ComputeHash(file)).Replace("-","") != hash)
                throw new InvalidDataException(T("File verification failed   ","فشل التحقق من الملف ") + name);
    }

    static string Prepare(string destination, Action<int,string> progress)
    {
        var payload=ReadManifest();
        int i=0;
        bool recoverImages=false;
        foreach (var item in payload)
        {
            string name=item.Key.Replace('\\','/');
            if (destination!=null && (name==SetupFiles.Config || SetupFiles.IsMovie(name)))
                continue;
            if (name==SetupImages.Name &&
                !SetupImages.Matches(Path.Combine(Source,item.Key),item.Value)) {
                if (destination==null)
                    throw new IOException(T("The images are missing or damaged. Install to recover them from GitHub.",
                        "صور اللعبة مفقودة أو تالفة. اضغط تثبيت لاستعادتها من GitHub."));
                recoverImages=true;
            } else Check(Source,item.Key,item.Value);
            progress(++i*(destination==null ? 100 : 40)/payload.Count,null);
        }
        if (destination==null) return null;
        string target=Path.GetFullPath(destination.Trim()).TrimEnd('\\','/');
        if (target.Length>156 || target.Length<4 || target.StartsWith(@"\\") ||
            target.StartsWith(Source,StringComparison.OrdinalIgnoreCase) ||
            target.IndexOfAny(new char[]{'%','!'})>=0)
            throw new IOException(T("Choose a short local path outside the current folder.","اختر مساراً محلياً قصيراً خارج مجلد النسخة الحالية."));
        if (Directory.Exists(target) || File.Exists(target))
            throw new IOException(T("This folder exists. Choose a new name to preserve your files.","المجلد موجود بالفعل. اختر اسماً جديداً للحفاظ على ملفاتك."));
        if (new DriveInfo(Path.GetPathRoot(target)).AvailableFreeSpace < 805306368L)
            throw new IOException(T("At least 768 MiB of free space is required.","تحتاج إلى 768 ميجابايت على الأقل من المساحة المتاحة."));
        string stage=target+".install-"+Guid.NewGuid().ToString("N");
        Directory.CreateDirectory(stage);
        var created=new List<string>();
        try
        {
            i=0;
            foreach (var item in payload)
            {
                string output=Path.Combine(stage,item.Key);
                Directory.CreateDirectory(Path.GetDirectoryName(output));
                string name=item.Key.Replace('\\','/');
                if (name==SetupFiles.Config) {
                    SetupFiles.WriteConfig(stage,created);
                } else if (SetupFiles.IsMovie(name)) {
                    string input=Path.Combine(Source,item.Key);
                    if (File.Exists(input)) File.Copy(input,output,false);
                    else using (File.Create(output)) {}
                    created.Add(output);
                } else if (recoverImages && name==SetupImages.Name) {
                    created.Add(output);
                    System.Net.ServicePointManager.SecurityProtocol=System.Net.SecurityProtocolType.Tls12;
                    SetupImages.Download(output,"Eng-Ahmet/TMNT2","main",item.Value,text=>progress(40,text));
                } else {
                    File.Copy(Path.Combine(Source,item.Key),output,false);
                    created.Add(output);
                }
                if (name!=SetupFiles.Config && !SetupFiles.IsMovie(name)) Check(stage,item.Key,item.Value);
                progress(40+(++i*59)/payload.Count,T("Installing files","جارٍ تثبيت الملفات"));
            }
            SetupFiles.InstallLaunchers(stage,created);
            File.Copy(Assembly.GetExecutingAssembly().Location, Path.Combine(stage,"Setup.exe"),false);
            created.Add(Path.Combine(stage,"Setup.exe"));
            Directory.Move(stage,target);
        }
        catch
        {
            // Only remove the copies this attempt made. Never recurse through user data.
            foreach (string file in created) { try { File.Delete(file); } catch (IOException) {} }
            throw;
        }
        progress(100,null);
        return target;
    }

    static void Link(string dest,Environment.SpecialFolder place)
    {
        string shortcut=Path.Combine(Environment.GetFolderPath(place),"TMNT 2 - Battle Nexus QHD.lnk");
        string original=shortcut;
        for (int i=2;File.Exists(shortcut);++i) shortcut=Path.ChangeExtension(original,null)+" ("+i+").lnk";
        dynamic shell=Activator.CreateInstance(Type.GetTypeFromProgID("WScript.Shell",true));
        dynamic entry=shell.CreateShortcut(shortcut);
        entry.TargetPath=Path.Combine(dest,"TMNT2.exe");
        entry.IconLocation=Path.Combine(dest,"TMNT2.exe")+",0";
        entry.WorkingDirectory=dest;
        entry.Save();
    }

    void Place(Control parent,Control c,string text,int x,int y,int w,int h)
    {
        c.Text=text; c.SetBounds(x,y,w,h); parent.Controls.Add(c);
    }

    GameSetup()
    {
        Text=TitleText+"  /  Expanded Edition";
        Font=new Font("Segoe UI",10.5f);
        StartPosition=FormStartPosition.CenterScreen;
        FormBorderStyle=FormBorderStyle.FixedDialog;
        MaximizeBox=false;
        ClientSize=new Size(628,402);
        BackColor=Color.FromArgb(14,29,39);
        ForeColor=Color.White;

        var title=new Label {Font=new Font("Segoe UI",16,FontStyle.Bold), ForeColor=Color.FromArgb(190,245,79),
                              TextAlign=ContentAlignment.MiddleLeft,RightToLeft=RightToLeft.No};
        var intro=new Label();
        var destination=new Label();
        var note=new Label {ForeColor=Color.LightGray};
        Place(this,title,"",25,12,418,47);
        Place(this,intro,"",24,72,580,35);
        Place(this,options,"",0,111,628,161);
        Place(options,destination,"",22,0,581,27);
        folder.RightToLeft=RightToLeft.No;
        Place(options,folder,Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData),
             "Games","TMNT2-QHD"),132,33,470,31);
        var browse=new Button {BackColor=Color.FromArgb(54,80,95),FlatStyle=FlatStyle.Flat};
        Place(options,browse,"",25,31,96,32);
        browse.Click+=delegate {
            using (var dialog=new FolderBrowserDialog { Description=T("Choose where to install the game","اختر مكان إنشاء مجلد اللعبة") })
                if (dialog.ShowDialog()==DialogResult.OK) folder.Text=Path.Combine(dialog.SelectedPath,"TMNT2-QHD");
        };
        links.Checked=true;
        Place(options,links,"",22,74,580,29);
        Place(options,note,"",25,116,578,36);
        Place(this,bar,"",25,273,577,9);
        Place(this,status,"",25,293,577,36);
        install.BackColor=Color.FromArgb(190,245,79);
        install.ForeColor=BackColor;
        install.FlatStyle=FlatStyle.Flat;
        Place(this,install,"",395,339,207,42);
        var verify=new Button {BackColor=Color.FromArgb(54,80,95),FlatStyle=FlatStyle.Flat};
        Place(this,verify,"",25,339,165,42);
        var language=EditionBrand.Apply(this,"Eng-Ahmet/TMNT2",delegate {
            Text=T("TMNT 2   /   Portable Setup","TMNT 2   /   تثبيت النسخة المحمولة");
            title.Text=T("TMNT 2   /   PORTABLE SETUP","TMNT 2   /   النسخة المحمولة");
            foreach (Control c in new Control[]{intro,destination,links,note,status}) c.RightToLeft=EditionBrand.Direction;
            intro.Text=T("QHD graphics, training and local multiplayer","تثبيت اللعبة   •   دقة QHD   •   تدريب ولعب جماعي على الشبكة المحلية");
            destination.Text=T("New installation folder","اختر مجلدًا جديدًا على جهازك");
            browse.Text=T("Browse","تصفح");
            links.Text=T("Create shortcuts on the desktop and Start menu","إضافة اختصار على سطح المكتب وفي قائمة ابدأ");
            note.Text=T("Setup downloads missing game images from GitHub automatically.",
                "ينزّل المثبّت صور اللعبة الناقصة تلقائيًا من GitHub.");
            install.Text=installed==null?T("Install","تثبيت"):T("Play","تشغيل اللعبة");
            verify.Text=T("Verify files","فحص الملفات");
            status.Text=installed!=null?T("Installation complete. The game is ready.","اكتمل تثبيت اللعبة."):
                bar.Value==100?T("All files verified.","تم التحقق من جميع الملفات."):"";
        });
        ActiveControl=install;
        install.Click+=delegate {
            if (installed==null) job.RunWorkerAsync(folder.Text);
            else { Process.Start(new ProcessStartInfo(Path.Combine(installed,"TMNT2.exe")){
                       WorkingDirectory=installed,UseShellExecute=true}); Close(); }
        };
        verify.Click+=delegate { job.RunWorkerAsync(null); };
        job.WorkerReportsProgress=true;
        job.DoWork+=(s,e)=>{ e.Result=Prepare((string)e.Argument,(p,msg)=>job.ReportProgress(p,msg)); };
        job.ProgressChanged+=(s,e)=>{bar.Value=e.ProgressPercentage; if (e.UserState!=null) status.Text=(string)e.UserState;};
        EventHandler begin=delegate {
            if (!job.IsBusy) return;
            language.Enabled=options.Enabled=install.Enabled=verify.Enabled=false;
            bar.Value=0; status.Text=T("Verifying files and preparing the game…","جارٍ فحص الملفات وتجهيز اللعبة…");
        };
        install.Click+=begin; verify.Click+=begin;
        FormClosing+=(s,e)=>{if (job.IsBusy) e.Cancel=true;};
        job.RunWorkerCompleted+=(s,e)=>{
            language.Enabled=options.Enabled=install.Enabled=verify.Enabled=true;
            if (e.Error!=null) {
                status.Text=T("Setup could not finish.","لم تكتمل العملية.");
                MessageBox.Show(this,EditionBrand.Error(e.Error),TitleText,MessageBoxButtons.OK,MessageBoxIcon.Warning);
            } else if (e.Result==null) status.Text=T("All files verified.","اكتمل فحص الملفات بنجاح.");
            else {
                installed=(string)e.Result;
                options.Enabled=verify.Enabled=false;
                install.Text=T("Play","تشغيل اللعبة");
                status.Text=T("Installation complete. The game is ready.","اكتمل التثبيت. اللعبة جاهزة للتشغيل.");
                if (links.Checked) try {
                    Link(installed,Environment.SpecialFolder.DesktopDirectory);
                    Link(installed,Environment.SpecialFolder.Programs);
                } catch (Exception) { MessageBox.Show(this,T("Installed, but the shortcut could not be created.","اكتمل التثبيت وتعذر إنشاء الاختصار."),TitleText); }
            }
        };

    }

    [STAThread]
    static int Main(string[] args)
    {
        if (args.Length>0) {
            try {
                if (args.Length==1 && args[0]=="--verify") Prepare(null,(p,msg)=>{});
                else if (args.Length==2 && args[0]=="--install") Prepare(args[1],(p,msg)=>{});
                else return 2;
                return 0;
            } catch (Exception ex) {Console.Error.WriteLine(ex.Message); return 1;}
        }
        Application.EnableVisualStyles();
        Application.SetCompatibleTextRenderingDefault(false);
        Application.Run(new GameSetup());
        return 0;
    }
}
