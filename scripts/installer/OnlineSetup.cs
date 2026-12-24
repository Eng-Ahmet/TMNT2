// Public bootstrapper or personal offline installer, depending on the Seed resource.
using System;
using System.IO;
using System.IO.Compression;
using System.Reflection;
using System.Collections.Generic;
using System.ComponentModel;
using System.Diagnostics;
using System.Drawing;
using System.Net;
using System.Security.Cryptography;
using System.Web.Script.Serialization;
using System.Windows.Forms;

internal sealed class OnlineSetup : Form
{
    static string T(string en,string ar) { return EditionBrand.T(en,ar); }
    const string Asset = "TMNT2-Update.zip";
    const long Limit = 128L*1024*1024;
    static readonly Assembly Self=Assembly.GetExecutingAssembly();
    static readonly bool Embedded=Self.GetManifestResourceInfo("Seed")!=null;
    static readonly Dictionary<string,string> Data=new Dictionary<string,string>();
    static readonly Dictionary<string,string> Code=new Dictionary<string,string>();
    static readonly string Repo;
    static OnlineSetup()
    {
        using (var src=new StreamReader(Self.GetManifestResourceStream("Files")))
        {
            Repo=src.ReadLine();
            string line;
            while ((line=src.ReadLine())!=null)
            {
                string[] fields=line.Split(' ');
                (fields[0]=="code"?Code:Data).Add(fields[2],fields[1]);
            }
        }
        ServicePointManager.SecurityProtocol=SecurityProtocolType.Tls12;
    }
    static string Hash(Stream stream)
    {
        using (var sha=SHA256.Create()) return BitConverter.ToString(sha.ComputeHash(stream)).Replace("-","");
    }
    static void Copy(Stream input,Stream output,long size)
    {
        byte[] buffer=new byte[65536];
        int n;
        while ((n=input.Read(buffer,0,buffer.Length))>0)
        {
            if ((size-=n)<0) throw new InvalidDataException(T("The download exceeds its expected size.","حجم التنزيل أكبر من الحجم المتوقع"));
            output.Write(buffer,0,n);
        }
        if (size!=0) throw new InvalidDataException(T("Incomplete download.","التنزيل غير مكتمل"));
    }
    public class Attachment { public string Tag; public string name {get;set;} public string digest {get;set;} public string browser_download_url {get;set;} public long size {get;set;} }
    public class Release { public string tag_name {get;set;} public Attachment[] assets {get;set;} }
    static HttpWebResponse Fetch(Uri uri)
    {
        for (int i=0;i<5;i++)
        {
            if (uri.Scheme!="https" || !uri.IsDefaultPort || uri.UserInfo.Length!=0 ||
                !(uri.Host=="api.github.com" || uri.Host=="github.com" ||
                  uri.Host.EndsWith(".githubusercontent.com",StringComparison.OrdinalIgnoreCase)))
                throw new InvalidDataException(T("Invalid download address.","عنوان التنزيل غير صالح"));
            var req=(HttpWebRequest)WebRequest.Create(uri);
            req.UserAgent="TMNT2-Windows-Setup";
            req.AllowAutoRedirect=false;
            req.Timeout=12000;
            req.ReadWriteTimeout=30000;
            var res=(HttpWebResponse)req.GetResponse();
            if (res.StatusCode==HttpStatusCode.OK) return res;
            using (res)
            {
                var location=res.Headers["Location"];
                if (String.IsNullOrEmpty(location)) throw new InvalidDataException(T("Unexpected server response.","صيغة رد غير متوقعة"));
                uri=new Uri(uri,location);
            }
        }
        throw new InvalidDataException(T("Could not access the update.","تعذّر الوصول إلى ملف التحديث"));
    }
    static Attachment Latest()
    {
        using (var response=Fetch(new Uri("https://api.github.com/repos/"+Repo+"/releases/latest")))
        using (var src=new StreamReader(response.GetResponseStream()))
        {
            char[] chars=new char[1024*1024];
            int n=src.ReadBlock(chars,0,chars.Length);
            if (n==chars.Length) throw new InvalidDataException(T("Release information exceeds the size limit.","بيانات الإصدار كبيرة جدًا"));
            var release=new JavaScriptSerializer().Deserialize<Release>(new string(chars,0,n));
            if (release==null || release.assets==null || String.IsNullOrEmpty(release.tag_name) ||
                !System.Text.RegularExpressions.Regex.IsMatch(release.tag_name,@"^v\d+\.\d+\.\d+$")) return null;
            foreach (var a in release.assets)
                if (a.name==Asset)
                {
                    if (a.size<=0 || a.size>Limit || a.digest==null || a.digest.Length!=71 ||
                        !a.digest.StartsWith("sha256:",StringComparison.Ordinal) ||
                        !String.Equals(a.browser_download_url,"https://github.com/"+Repo+"/releases/download/"+release.tag_name+"/"+Asset,StringComparison.OrdinalIgnoreCase))
                        throw new InvalidDataException(T("Release verification details are incomplete.","بيانات التحقق من الإصدار غير مكتملة"));
                    a.Tag=release.tag_name;
                    return a;
                }
        }
        return null;
    }
    static MemoryStream Download(Attachment a)
    {
        using (var response=Fetch(new Uri(a.browser_download_url)))
        using (var src=response.GetResponseStream())
        {
            var bytes=new MemoryStream((int)a.size);
            Copy(src,bytes,a.size);
            bytes.Position=0;
            if (!String.Equals(Hash(bytes),a.digest.Substring(7),StringComparison.OrdinalIgnoreCase))
                throw new InvalidDataException(T("The update failed verification.","فشل التحقق من سلامة التحديث"));
            bytes.Position=0;
            return bytes;
        }
    }
    static List<string> created=new List<string>();
    static void Write(string stage,string name,Stream src,string expected)
    {
        // Only names compiled into this installer ever reach this method.
        var path=Path.Combine(stage,name);
        Directory.CreateDirectory(Path.GetDirectoryName(path));
        using (var f=new FileStream(path,FileMode.CreateNew,FileAccess.ReadWrite,FileShare.None))
        {
            created.Add(path);
            // Folder and ZIP imports both come from outside the installer.
            byte[] block=new byte[65536];
            int n;
            while ((n=src.Read(block,0,block.Length))>0)
            {
                if (f.Length+n>512L*1024*1024) throw new InvalidDataException(T("Invalid installation file size.","حجم ملف التثبيت غير صالح"));
                f.Write(block,0,n);
            }
            f.Position=0;
            if (expected!=null && Hash(f)!=expected) throw new InvalidDataException(T("This file does not match the required version   ","ملف غير مطابق للنسخة المطلوبة   ")+name);
        }
    }
    static void Update(string stage,Stream bytes,bool fixture)
    {
        using (var zip=new ZipArchive(bytes,ZipArchiveMode.Read,true))
        {
            long total=0;
            var seen=new HashSet<string>();
            foreach (var item in zip.Entries)
            {
                if (!Code.ContainsKey(item.FullName) || !seen.Add(item.FullName) ||
                    item.Length<=0 || item.Length>Limit-total)
                    throw new InvalidDataException(T("Unexpected file in the update.","ملف غير متوقع في التحديث"));
                total+=item.Length;
            }
            if (seen.Count!=Code.Count) throw new InvalidDataException(T("The update is incomplete.","ملفات التحديث ناقصة"));
            foreach (string name in Code.Keys)
                using (var src=zip.GetEntry(name).Open()) Write(stage,name,src,fixture?Code[name]:null);
        }
    }
    static string DataPath(string root,string name)
    {
        if (File.Exists(Path.Combine(root,"TMNT.DAT"))) {
            if (name==SetupImages.Name)
                return Path.Combine(Path.GetDirectoryName(root.TrimEnd('\\','/'))??root,name);
            if (name.StartsWith("game/",StringComparison.Ordinal)) return Path.Combine(root,name.Substring(5));
        }
        return Path.Combine(root,name);
    }
    static string DetectSource(string dir)
    {
        var local=Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData);
        foreach (string root in new[]{dir,Path.Combine(local,"TMNT2-QHD"),Path.Combine(local,@"Games\TMNT2-QHD")})
            if (File.Exists(DataPath(root,"game/TMNT.DAT"))) return root;
        // Preserve automatic import for existing personal bundles.
        try {
            string[] candidates=Directory.GetFiles(dir,"TMNT2*QHD*.zip");
            if (candidates.Length==1) return candidates[0];
        } catch (IOException) {} catch (UnauthorizedAccessException) {}
        return "";
    }

    static void CheckSource(string source)
    {
        if (Directory.Exists(source)) {
            foreach (string name in Data.Keys)
                if (name!=SetupImages.Name && !File.Exists(DataPath(source,name)))
                    throw new IOException(T("Missing game file   ","ملف لعبة مفقود   ")+name);
            return;
        }
        if (!File.Exists(source) || !String.Equals(Path.GetExtension(source),".zip",StringComparison.OrdinalIgnoreCase))
            throw new IOException(T("Select the folder containing TMNT.DAT. On an empty PC use your personal TMNT2-Setup.exe.",
                "اختر المجلد الذي يحتوي على TMNT.DAT. لجهاز جديد، استخدم المثبّت الشخصي TMNT2-Setup.exe."));
    }

    static void CheckArchive(ZipArchive zip)
    {
        var seen=new HashSet<string>();
        long remaining=768L*1024*1024;
        foreach (var e in zip.Entries)
        {
            // Never install code, saves or paths supplied by an external ZIP.
            if (!Data.ContainsKey(e.FullName)) continue;
            if (!seen.Add(e.FullName) || e.Length<0 || e.Length>remaining)
                throw new InvalidDataException(T("Duplicate data or unexpected file size.","بيانات متكررة أو بحجم غير متوقع"));
            remaining-=e.Length;
        }
        if (seen.Count!=Data.Count && (seen.Contains(SetupImages.Name) || seen.Count!=Data.Count-1))
            throw new InvalidDataException(T("Original game data is incomplete.","بيانات اللعبة الأصلية غير مكتملة."));
    }

    static string Install(string dest,string source,bool online,string test,Action<int,string> progress)
    {
        string target=Path.GetFullPath(dest.Trim()).TrimEnd('\\','/');
        if (target.Length<4 || target.Length>155 || target.StartsWith(@"\\") ||
            target.IndexOfAny(new char[]{'%','!'})>=0 || Directory.Exists(target) || File.Exists(target))
            throw new IOException(T("Choose a new, short local path. Existing folders are preserved.","اختر مسارًا محليًا جديدًا وقصيرًا. لن يتم استبدال أي مجلد موجود."));
        if (new DriveInfo(Path.GetPathRoot(target)).AvailableFreeSpace<1073741824L)
            throw new IOException(T("At least 1 GiB of free space is required.","يلزم توفير جيجابايت واحدة على الأقل"));
        source=source.Trim().Trim('"');
        if (!Embedded) CheckSource(source);
        var stage=target+".part-"+Guid.NewGuid().ToString("N");
        string result=T("Installed the included version offline.","تم تثبيت النسخة المدمجة بدون إنترنت");
        Stream patch=null;
        Attachment fetched=null;
        if (online)
        {
            progress(4,T("Checking GitHub for the latest release","جارٍ البحث عن آخر إصدار على GitHub"));
            try
            {
                var a=Latest();
                if (a!=null)
                {
                    progress(12,T("Downloading and verifying the update","جارٍ تنزيل التحديث والتحقق من سلامته"));
                    patch=Download(a);
                    fetched=a;
                    result=T("Installed the latest GitHub release.","تم تثبيت آخر إصدار من GitHub");
                }
                else result=T("No update is available. Installed the included version.","لا يوجد تحديث متاح. تم تثبيت النسخة المدمجة");
            }
            catch (WebException)
            {
                if (!Embedded) throw new IOException(T("Could not download the update. Check your internet connection and the public release.","تعذر تنزيل التحديث. تحقق من الإنترنت ومن وجود إصدار عام على GitHub"));
                result=T("GitHub was unavailable. Installed the included version.","تعذّر الوصول للإصدار العام. تم تثبيت النسخة المدمجة");
            }
        }
        if (test!=null) patch=File.OpenRead(test);
        if (!Embedded && patch==null) throw new IOException(T("No compatible public release is available.","لا يوجد إصدار عام مناسب للتنزيل"));
        created.Clear();
        try
        {
            using (patch)
            using (var seed=Embedded?Self.GetManifestResourceStream("Seed"):File.Exists(source)?File.OpenRead(source):null)
            using (var zip=seed==null?null:new ZipArchive(seed,ZipArchiveMode.Read))
            {
                if (zip!=null) CheckArchive(zip);
                // Validate original data first. Never fetch retail assets or game saves.
                int i=0;
                foreach (var item in Data)
                {
                    if (item.Key==SetupImages.Name) continue;
                    progress(22+40*i++/Data.Count,T("Checking game data   ","جارٍ التحقق من بيانات اللعبة   ")+item.Key);
                    using (var src=zip!=null?zip.GetEntry(item.Key).Open():File.OpenRead(DataPath(source,item.Key)))
                        Write(stage,item.Key,src,item.Value);
                }
                string images=SetupImages.Name;
                string expected=Data[images];
                string local=zip==null?DataPath(source,images):null;
                var entry=zip==null?null:zip.GetEntry(images);
                progress(64,T("Checking game images","جارٍ التحقق من صور اللعبة"));
                if (entry!=null || (local!=null && SetupImages.Matches(local,expected)))
                {
                    using (var input=entry!=null?entry.Open():File.OpenRead(local))
                        Write(stage,images,input,expected);
                }
                else
                {
                    if (Embedded || fetched==null)
                        throw new InvalidDataException(T("Image recovery requires an online installation.","يلزم الاتصال بالإنترنت لاستعادة صور اللعبة."));
                    string output=Path.Combine(stage,images);
                    created.Add(output);
                    SetupImages.Download(output,Repo,fetched.Tag,expected,msg=>progress(72,msg));
                }
                progress(90,T("Preparing the launcher and multiplayer","جارٍ تجهيز المشغّل واللعب الجماعي"));
                if (patch!=null) Update(stage,patch,test!=null);
                else if (Embedded) foreach (var item in Code)
                    using (var src=zip.GetEntry(item.Key).Open()) Write(stage,item.Key,src,item.Value);
                else throw new InvalidDataException(T("A verified GitHub update is required.","يلزم تحديث موثّق من GitHub"));
            }
            if (fetched!=null)
            {
                string state=Path.Combine(stage,@"build\updates");
                Directory.CreateDirectory(state);
                File.WriteAllLines(Path.Combine(state,"base.txt"),new[]{fetched.Tag,fetched.digest.Substring(7)});
            }
            Directory.Move(stage,target);
            return result;
        }
        catch
        {
            foreach (string f in created) try { File.Delete(f); } catch (IOException) {}
            throw;
        }
    }
    readonly TextBox folder=new TextBox(), source=new TextBox();
    readonly CheckBox online=new CheckBox(), shortcut=new CheckBox();
    readonly Label state=new Label(), sourceLabel=new Label(), destinationLabel=new Label(), downloadLabel=new Label();
    readonly Button go=new Button(), pickSource=new Button(), pickFolder=new Button();
    readonly ProgressBar bar=new ProgressBar();
    readonly BackgroundWorker job=new BackgroundWorker();
    string installed;
    bool shortcutFailed;

    void Place(Control c,int x,int y,int w,int h)
    {
        c.SetBounds(x,y,w,h);
        Controls.Add(c);
    }
    void PathRow(TextBox box,Button browse,int y,string text)
    {
        box.RightToLeft=RightToLeft.No;
        box.Text=text;
        Place(box,26,y,470,30);
        Place(browse,504,y-2,100,32);
        browse.Click+=delegate {
            using (var d=new FolderBrowserDialog()) {
                d.Description=box==source?T("Select the folder containing TMNT.DAT","اختر مجلد اللعبة الذي يحتوي على TMNT.DAT"):
                    T("Choose where to install the game","اختر مكان تثبيت اللعبة");
                if (d.ShowDialog()==DialogResult.OK)
                    box.Text=box==source?d.SelectedPath:Path.Combine(d.SelectedPath,"TMNT2-QHD");
            }
        };
    }
    void Hint()
    {
        if (installed!=null)
            state.Text=shortcutFailed?T("Installed. Open run_tmnt2.bat in your game folder. The shortcut could not be created.",
                "اكتمل التثبيت وتعذر إنشاء الاختصار. افتح run_tmnt2.bat من مجلد اللعبة."):
                T("Installation complete. The game is ready.","اكتمل التثبيت. اللعبة جاهزة للتشغيل.");
        else if (Embedded)
            state.Text=T("All game data is included. You can install offline.","كل بيانات اللعبة مدمجة. يمكنك التثبيت دون إنترنت.");
        else if (String.IsNullOrWhiteSpace(source.Text))
            state.Text=T("Select an existing game folder. On an empty PC use your personal TMNT2-Setup.exe.",
                "اختر مجلد اللعبة الأصلية. لجهاز جديد، استخدم المثبّت الشخصي TMNT2-Setup.exe.");
        else
            state.Text=T("Game data will be verified. Your source files and saves stay in place.",
                "سيتحقق المثبّت من بيانات اللعبة ويحافظ على ملفاتك الأصلية وملفات الحفظ.");
    }
    OnlineSetup()
    {
        StartPosition=FormStartPosition.CenterScreen;
        FormBorderStyle=FormBorderStyle.FixedDialog; MaximizeBox=false;
        Font=new Font("Segoe UI",10.5f);
        ForeColor=Color.WhiteSmoke;
        int offset=Embedded?0:80;
        ClientSize=new Size(630,334+offset);
        var title=new Label{Font=new Font("Segoe UI",16,FontStyle.Bold),ForeColor=Color.FromArgb(179,249,75)};
        Place(title,22,17,422,42);
        if (!Embedded)
        {
            Place(sourceLabel,26,63,578,26);
            PathRow(source,pickSource,94,DetectSource(AppDomain.CurrentDomain.BaseDirectory));
        }
        Place(destinationLabel,26,64+offset,578,25);
        var home=Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData),"TMNT2-QHD");
        var target=home;
        for(int i=2;Directory.Exists(target) || File.Exists(target);++i) target=home+"-"+i;
        PathRow(folder,pickFolder,94+offset,target);
        if (Embedded) Place(online,26,138+offset,580,28);
        else {
            downloadLabel.ForeColor=Color.FromArgb(153,219,253);
            Place(downloadLabel,26,138+offset,578,26);
        }
        online.Checked=true;
        state.TextAlign=ContentAlignment.MiddleLeft;
        Place(state,26,168+offset,578,48);
        Place(bar,26,220+offset,578,10);
        Place(shortcut,26,262+offset,350,32);
        shortcut.Checked=true;
        Place(go,414,253+offset,190,52);
        foreach (Control c in Controls) if (c is Button) {
            c.BackColor=c==go?Color.FromArgb(179,249,75):Color.FromArgb(42,72,93);
            c.ForeColor=c==go?Color.FromArgb(8,21,37):Color.White;
            ((Button)c).FlatStyle=FlatStyle.Flat;
            ((Button)c).FlatAppearance.BorderSize=0;
        }
        source.TextChanged+=delegate { if (!job.IsBusy) Hint(); };
        var language=EditionBrand.Apply(this,Repo,delegate {
            Text=T("TMNT 2   /   Expanded Edition Setup","TMNT 2   /   تثبيت النسخة المعدّلة");
            title.Text=Embedded?T("TMNT 2   /   FULL SETUP","TMNT 2   /   التثبيت الكامل"):
                T("TMNT 2   /   ONLINE SETUP","TMNT 2   /   التثبيت عبر الإنترنت");
            foreach (Control c in new Control[]{sourceLabel,destinationLabel,online,downloadLabel,shortcut,state})
                c.RightToLeft=EditionBrand.Direction;
            sourceLabel.Text=T("Original game folder   ·   contains TMNT.DAT","مجلد اللعبة الأصلية   ·   يحتوي على TMNT.DAT");
            destinationLabel.Text=T("New installation folder","مجلد التثبيت الجديد");
            pickSource.Text=pickFolder.Text=T("Browse","تصفح");
            online.Text=T("Download the latest update from GitHub during setup","تنزيل آخر تحديث من GitHub أثناء التثبيت");
            downloadLabel.Text=T("Setup downloads the update and any missing game images from GitHub.",
                "ينزّل المثبّت التحديث وصور اللعبة الناقصة تلقائيًا من GitHub.");
            shortcut.Text=T("Create a desktop shortcut","إنشاء اختصار على سطح المكتب");
            go.Text=installed==null?T("Install","تثبيت"):T("Play","تشغيل اللعبة");
            Hint();
        });
        ActiveControl=go;
        AcceptButton=go;
        job.WorkerReportsProgress=true;
        job.ProgressChanged+=delegate(object o,ProgressChangedEventArgs e) {bar.Value=e.ProgressPercentage; state.Text=(string)e.UserState;};
        job.DoWork+=delegate(object o,DoWorkEventArgs e) {
            var args=(string[])e.Argument;
            e.Result=Install(args[0],args[1],args[2]=="yes",null,(n,msg)=>job.ReportProgress(n,msg));
            installed=Path.GetFullPath(args[0].Trim());
        };
        job.RunWorkerCompleted+=delegate(object o,RunWorkerCompletedEventArgs e) {
            language.Enabled=go.Enabled=true;
            if (e.Error!=null) {
                state.Text=EditionBrand.Error(e.Error); bar.Value=0;
                pickSource.Enabled=pickFolder.Enabled=shortcut.Enabled=folder.Enabled=source.Enabled=true; online.Enabled=Embedded; return;
            }
            bar.Value=100; state.Text=(string)e.Result; go.Text=T("Play","تشغيل اللعبة");
            if (shortcut.Checked)
            {
                try
                {
                    string name=Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.DesktopDirectory),"TMNT 2 QHD");
                    var link=name+".lnk";
                    for (int i=2;File.Exists(link);++i) link=name+" ("+i+").lnk";
                    dynamic shell=Activator.CreateInstance(Type.GetTypeFromProgID("WScript.Shell",true));
                    dynamic entry=shell.CreateShortcut(link);
                    entry.TargetPath=Path.Combine(installed,"run_tmnt2.bat");
                    entry.IconLocation=Path.Combine(installed,@"bin\win\d3d9\release\TMNT2.exe")+",0";
                    entry.WorkingDirectory=installed;
                    entry.Save();
                }
                catch (Exception) {shortcutFailed=true; Hint();}
            }
        };
        go.Click+=delegate {
            if (installed!=null) {
                Process.Start(new ProcessStartInfo(Path.Combine(installed,"run_tmnt2.bat")) {WorkingDirectory=installed,UseShellExecute=true});
                Close();return;
            }
            language.Enabled=pickSource.Enabled=pickFolder.Enabled=go.Enabled=shortcut.Enabled=folder.Enabled=source.Enabled=online.Enabled=false;
            job.RunWorkerAsync(new[]{folder.Text,source.Text,online.Checked?"yes":"no"});
        };
        FormClosing+=delegate(object s,FormClosingEventArgs e) {e.Cancel=job.IsBusy;};
    }
    [STAThread] static int Main(string[] args)
    {
        if (args.Length==0) {Application.EnableVisualStyles();Application.Run(new OnlineSetup());return 0;}
        try
        {
            bool test=args[0]=="--test" && args.Length==4;
            bool web=args[0]=="--online" && (args.Length==2 || args.Length==3);
            if (!test && !web && !(args.Length==2 && args[0]=="--offline")) return 2;
            string source=args.Length>=3?args[2]:Embedded?"":DetectSource(AppDomain.CurrentDomain.BaseDirectory);
            Install(args[1],source,web,test?args[3]:null,(n,m)=>{});
            return 0;
        }
        catch (Exception e) {Console.Error.WriteLine(e.Message);return 1;}
    }
}
