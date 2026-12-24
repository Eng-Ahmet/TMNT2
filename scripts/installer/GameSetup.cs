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
            throw new InvalidDataException("Missing package files.");
        return entries;
    }

    static void Check(string root, string name, string hash)
    {
        using (var algorithm = SHA256.Create())
        using (var file = File.OpenRead(Path.Combine(root,name)))
            if (BitConverter.ToString(algorithm.ComputeHash(file)).Replace("-","") != hash)
                throw new InvalidDataException("فشل التحقق من الملف " + name);
    }

    static string Prepare(string destination, Action<int> progress)
    {
        var payload=ReadManifest();
        int i=0;
        foreach (var item in payload)
        {
            Check(Source,item.Key,item.Value);
            progress(++i*(destination==null ? 100 : 40)/payload.Count);
        }
        if (destination==null) return null;
        string target=Path.GetFullPath(destination.Trim()).TrimEnd('\\','/');
        if (target.Length>156 || target.Length<4 || target.StartsWith(@"\\") ||
            target.StartsWith(Source,StringComparison.OrdinalIgnoreCase) ||
            target.IndexOfAny(new char[]{'%','!'})>=0)
            throw new IOException("اختر مساراً محلياً قصيراً خارج مجلد النسخة الحالية.");
        if (Directory.Exists(target) || File.Exists(target))
            throw new IOException("المجلد موجود بالفعل. اختر اسماً جديداً للحفاظ على ملفاتك.");
        if (new DriveInfo(Path.GetPathRoot(target)).AvailableFreeSpace < 805306368L)
            throw new IOException("تحتاج إلى 768 ميجابايت على الأقل من المساحة المتاحة.");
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
                File.Copy(Path.Combine(Source,item.Key),output,false);
                created.Add(output);
                Check(stage,item.Key,item.Value);
                progress(40+(++i*59)/payload.Count);
            }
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
        progress(100);
        return target;
    }

    static void Link(string dest,Environment.SpecialFolder place)
    {
        string shortcut=Path.Combine(Environment.GetFolderPath(place),"TMNT 2 - Battle Nexus QHD.lnk");
        if (File.Exists(shortcut)) return;
        dynamic shell=Activator.CreateInstance(Type.GetTypeFromProgID("WScript.Shell",true));
        dynamic entry=shell.CreateShortcut(shortcut);
        entry.TargetPath=Path.Combine(dest,"run_tmnt2.bat");
        entry.IconLocation=Path.Combine(dest,@"bin\win\d3d9\release\TMNT2.exe")+",0";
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
        RightToLeft=RightToLeft.Yes;
        var title=new Label {Font=new Font("Segoe UI",20,FontStyle.Bold), ForeColor=Color.FromArgb(190,245,79),
                              TextAlign=ContentAlignment.MiddleLeft,RightToLeft=RightToLeft.No};
        Place(this,title,"TMNT 2    /    BATTLE NEXUS",25,14,575,51);
        Place(this,new Label(),"تثبيت اللعبة   •   دقة QHD   •   تدريب ولعب جماعي على الشبكة المحلية",20,76,583,34);
        Place(this,options,"",0,111,628,161);
        Place(options,new Label(),"اختر مجلداً جديداً على جهازك",22,0,581,27);
        folder.RightToLeft=RightToLeft.No;
        Place(options,folder,Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData),
             "Games","TMNT2-QHD"),132,33,470,31);
        var browse=new Button {BackColor=Color.FromArgb(54,80,95),FlatStyle=FlatStyle.Flat};
        Place(options,browse,"تغيير",25,31,96,32);
        browse.Click+=delegate {
            using (var dialog=new FolderBrowserDialog { Description="اختر مكان إنشاء مجلد اللعبة" })
                if (dialog.ShowDialog()==DialogResult.OK) folder.Text=Path.Combine(dialog.SelectedPath,"TMNT2-QHD");
        };
        links.Checked=true;
        Place(options,links,"إضافة اختصار على سطح المكتب وفي قائمة ابدأ",22,74,580,29);
        Place(options,new Label {ForeColor=Color.LightGray},
              "يمكنك أيضاً تشغيل run_tmnt2.bat من المجلد الحالي بدون تثبيت.",25,116,578,36);
        Place(this,bar,"",25,273,577,9);
        Place(this,status,"",25,293,577,36);
        install.BackColor=Color.FromArgb(190,245,79);
        install.ForeColor=BackColor;
        install.FlatStyle=FlatStyle.Flat;
        Place(this,install,"تثبيت اللعبة",395,339,207,42);
        var verify=new Button {BackColor=Color.FromArgb(54,80,95),FlatStyle=FlatStyle.Flat};
        Place(this,verify,"فحص الملفات",25,339,165,42);
        install.Click+=delegate {
            if (installed==null) job.RunWorkerAsync(folder.Text);
            else { Process.Start(new ProcessStartInfo(Path.Combine(installed,"run_tmnt2.bat")){
                       WorkingDirectory=installed,UseShellExecute=true}); Close(); }
        };
        verify.Click+=delegate { job.RunWorkerAsync(null); };
        job.WorkerReportsProgress=true;
        job.DoWork+=(s,e)=>{ e.Result=Prepare((string)e.Argument,p=>job.ReportProgress(p)); };
        job.ProgressChanged+=(s,e)=>{bar.Value=e.ProgressPercentage;};
        EventHandler begin=delegate {
            if (!job.IsBusy) return;
            options.Enabled=install.Enabled=verify.Enabled=false;
            bar.Value=0; status.Text="جارٍ فحص الملفات وتجهيز اللعبة…";
        };
        install.Click+=begin; verify.Click+=begin;
        FormClosing+=(s,e)=>{if (job.IsBusy) e.Cancel=true;};
        job.RunWorkerCompleted+=(s,e)=>{
            options.Enabled=install.Enabled=verify.Enabled=true;
            if (e.Error!=null) {
                status.Text="لم تكتمل العملية.";
                MessageBox.Show(this,e.Error.Message,TitleText,MessageBoxButtons.OK,MessageBoxIcon.Warning);
            } else if (e.Result==null) status.Text="اكتمل فحص الملفات بنجاح.";
            else {
                installed=(string)e.Result;
                options.Enabled=verify.Enabled=false;
                install.Text="تشغيل اللعبة";
                status.Text="اكتمل التثبيت. اللعبة جاهزة للتشغيل.";
                if (links.Checked) try {
                    Link(installed,Environment.SpecialFolder.DesktopDirectory);
                    Link(installed,Environment.SpecialFolder.Programs);
                } catch (Exception ex) { MessageBox.Show(this,"اكتمل التثبيت وتعذر إنشاء اختصار. "+ex.Message,TitleText); }
            }
        };
        EditionBrand.Apply(this,"Eng-Ahmet/TMNT2");
    }

    [STAThread]
    static int Main(string[] args)
    {
        if (args.Length>0) {
            try {
                if (args.Length==1 && args[0]=="--verify") Prepare(null,p=>{});
                else if (args.Length==2 && args[0]=="--install") Prepare(args[1],p=>{});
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
