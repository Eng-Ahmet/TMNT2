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
            if ((size-=n)<0) throw new InvalidDataException("حجم التنزيل أكبر من الحجم المتوقع");
            output.Write(buffer,0,n);
        }
        if (size!=0) throw new InvalidDataException("التنزيل غير مكتمل");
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
                throw new InvalidDataException("عنوان التنزيل غير صالح");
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
                if (String.IsNullOrEmpty(location)) throw new InvalidDataException("صيغة رد غير متوقعة");
                uri=new Uri(uri,location);
            }
        }
        throw new InvalidDataException("تعذّر الوصول إلى ملف التحديث");
    }
    static Attachment Latest()
    {
        using (var response=Fetch(new Uri("https://api.github.com/repos/"+Repo+"/releases/latest")))
        using (var src=new StreamReader(response.GetResponseStream()))
        {
            char[] chars=new char[1024*1024];
            int n=src.ReadBlock(chars,0,chars.Length);
            if (n==chars.Length) throw new InvalidDataException("بيانات الإصدار كبيرة جدًا");
            var release=new JavaScriptSerializer().Deserialize<Release>(new string(chars,0,n));
            if (release==null || release.assets==null || String.IsNullOrEmpty(release.tag_name) ||
                !System.Text.RegularExpressions.Regex.IsMatch(release.tag_name,@"^v\d+\.\d+\.\d+$")) return null;
            foreach (var a in release.assets)
                if (a.name==Asset)
                {
                    if (a.size<=0 || a.size>Limit || a.digest==null || a.digest.Length!=71 ||
                        !a.digest.StartsWith("sha256:",StringComparison.Ordinal) ||
                        !String.Equals(a.browser_download_url,"https://github.com/"+Repo+"/releases/download/"+release.tag_name+"/"+Asset,StringComparison.OrdinalIgnoreCase))
                        throw new InvalidDataException("بيانات التحقق من الإصدار غير مكتملة");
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
                throw new InvalidDataException("فشل التحقق من سلامة التحديث");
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
            src.CopyTo(f);
            f.Position=0;
            if (expected!=null && Hash(f)!=expected) throw new InvalidDataException("ملف غير مطابق للنسخة المطلوبة   "+name);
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
                    throw new InvalidDataException("ملف غير متوقع في التحديث");
                total+=item.Length;
            }
            if (seen.Count!=Code.Count) throw new InvalidDataException("ملفات التحديث ناقصة");
            foreach (string name in Code.Keys)
                using (var src=zip.GetEntry(name).Open()) Write(stage,name,src,fixture?Code[name]:null);
        }
    }
    static string Install(string dest,string source,bool online,string test,Action<int,string> progress)
    {
        string target=Path.GetFullPath(dest.Trim()).TrimEnd('\\','/');
        if (target.Length<4 || target.Length>155 || target.StartsWith(@"\\") ||
            target.IndexOfAny(new char[]{'%','!'})>=0 || Directory.Exists(target) || File.Exists(target))
            throw new IOException("اختر مسارًا محليًا جديدًا وقصيرًا. لن يتم استبدال أي مجلد موجود.");
        if (new DriveInfo(Path.GetPathRoot(target)).AvailableFreeSpace<1073741824L)
            throw new IOException("يلزم توفير جيجابايت واحدة على الأقل");
        var stage=target+".part-"+Guid.NewGuid().ToString("N");
        string result="تم تثبيت النسخة المدمجة بدون إنترنت";
        Stream patch=null;
        Attachment fetched=null;
        if (online)
        {
            progress(4,"جارٍ البحث عن آخر إصدار على GitHub");
            try
            {
                var a=Latest();
                if (a!=null)
                {
                    progress(12,"جارٍ تنزيل التحديث والتحقق من سلامته");
                    patch=Download(a);
                    fetched=a;
                    result="تم تثبيت آخر إصدار من GitHub";
                }
                else result="لا يوجد تحديث متاح. تم تثبيت النسخة المدمجة";
            }
            catch (WebException)
            {
                if (!Embedded) throw new IOException("تعذر تنزيل التحديث. تحقق من الإنترنت ومن وجود إصدار عام على GitHub");
                result="تعذّر الوصول للإصدار العام. تم تثبيت النسخة المدمجة";
            }
        }
        if (test!=null) patch=File.OpenRead(test);
        if (!Embedded && patch==null) throw new IOException("لا يوجد إصدار عام مناسب للتنزيل");
        created.Clear();
        try
        {
            using (patch)
            using (var seed=Embedded?Self.GetManifestResourceStream("Seed"):null)
            using (var zip=seed==null?null:new ZipArchive(seed,ZipArchiveMode.Read))
            {
                int i=0;
                foreach (var item in Data)
                {
                    progress(22+65*i++/Data.Count,"جارٍ التحقق من ملفات اللعبة   "+item.Key);
                    using (var src=Embedded?zip.GetEntry(item.Key).Open():File.OpenRead(Path.Combine(source,item.Key)))
                        Write(stage,item.Key,src,item.Value);
                }
                progress(90,"جارٍ تجهيز المشغّل واللعب الجماعي");
                if (patch!=null) Update(stage,patch,test!=null);
                else foreach (var item in Code)
                    using (var src=zip.GetEntry(item.Key).Open()) Write(stage,item.Key,src,item.Value);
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
    readonly Label state=new Label();
    readonly Button go=new Button();
    readonly ProgressBar bar=new ProgressBar();
    readonly BackgroundWorker job=new BackgroundWorker();
    string installed;
    void Place(Control c,int x,int y,int w,int h,string text)
    {
        c.SetBounds(x,y,w,h); c.Text=text; Controls.Add(c);
    }
    void PathRow(TextBox box,int y,string text)
    {
        var choose=new Button();
        Place(box,26,y,470,30,text);
        Place(choose,504,y-2,100,32,"تصفح");
        choose.Click+=delegate {
            using (var d=new FolderBrowserDialog())
                if (d.ShowDialog()==DialogResult.OK)
                    box.Text=box==source?d.SelectedPath:Path.Combine(d.SelectedPath,"TMNT2-QHD");
        };
        job.RunWorkerCompleted+=delegate {choose.Enabled=installed==null;};
        go.Click+=delegate {choose.Enabled=false;};
    }
    OnlineSetup()
    {
        Text="TMNT 2   •   Battle Nexus QHD";
        StartPosition=FormStartPosition.CenterScreen;
        FormBorderStyle=FormBorderStyle.FixedDialog; MaximizeBox=false;
        Font=new Font("Segoe UI",10.5f);
        BackColor=Color.FromArgb(21,29,39); ForeColor=Color.WhiteSmoke;
        int offset=Embedded?0:80;
        ClientSize=new Size(630,334+offset);
        var title=new Label{Font=new Font("Segoe UI",18,FontStyle.Bold),ForeColor=Color.Aquamarine};
        Place(title,22,18,592,46,Embedded?"TMNT 2     /     QHD SETUP":"TMNT 2     /     ONLINE SETUP");
        if (!Embedded)
        {
            Place(new Label{TextAlign=ContentAlignment.MiddleRight},26,65,578,25,"اختر مجلد نسختك الكاملة الذي يحتوي على مجلدَي game و archives");
            PathRow(source,94,AppDomain.CurrentDomain.BaseDirectory);
        }
        Place(new Label{TextAlign=ContentAlignment.MiddleRight},26,64+offset,578,25,"مسار التثبيت الجديد");
        var home=Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData),"TMNT2-QHD");
        var target=home;
        for(int i=2;Directory.Exists(target) || File.Exists(target);++i) target=home+"-"+i;
        PathRow(folder,94+offset,target);
        Place(online,26,138+offset,580,28,"GitHub   /   "+Repo+"     •     البحث عن تحديث تلقائيًا");
        online.Checked=true;online.Enabled=Embedded;
        state.TextAlign=ContentAlignment.MiddleRight;
        Place(state,22,174+offset,580,40,"سيتم تثبيت نسخة جديدة مع الحفاظ على ملفات الحفظ الحالية");
        Place(bar,26,220+offset,578,10,"");
        Place(shortcut,26,262+offset,360,32,"إنشاء اختصار على سطح المكتب");
        shortcut.Checked=true;
        Place(go,414,253+offset,190,52,"تثبيت");
        foreach (Control c in Controls) if (c is Button) { c.BackColor=Color.Aquamarine;c.ForeColor=BackColor; }
        AcceptButton=go;
        job.WorkerReportsProgress=true;
        job.ProgressChanged+=delegate(object o,ProgressChangedEventArgs e) {bar.Value=e.ProgressPercentage; state.Text=(string)e.UserState;};
        job.DoWork+=delegate(object o,DoWorkEventArgs e) {
            var args=(string[])e.Argument;
            e.Result=Install(args[0],args[1],args[2]=="yes",null,(n,msg)=>job.ReportProgress(n,msg));
            installed=Path.GetFullPath(args[0].Trim());
        };
        job.RunWorkerCompleted+=delegate(object o,RunWorkerCompletedEventArgs e) {
            go.Enabled=true;
            if (e.Error!=null) {
                state.Text=e.Error.Message; bar.Value=0;
                shortcut.Enabled=folder.Enabled=source.Enabled=true; online.Enabled=Embedded; return;
            }
            bar.Value=100; state.Text=(string)e.Result; go.Text="تشغيل اللعبة";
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
                catch (Exception) {state.Text="تم التثبيت. تعذر إنشاء الاختصار. يمكنك تشغيل اللعبة من مجلد التثبيت";}
            }
        };
        go.Click+=delegate {
            if (installed!=null) {
                Process.Start(new ProcessStartInfo(Path.Combine(installed,"run_tmnt2.bat")) {WorkingDirectory=installed,UseShellExecute=true});
                Close();return;
            }
            go.Enabled=shortcut.Enabled=folder.Enabled=source.Enabled=online.Enabled=false;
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
            if (!test && (args.Length!=2 || (args[0]!="--offline" && args[0]!="--online"))) return 2;
            Install(args[1],test?args[2]:AppDomain.CurrentDomain.BaseDirectory,args[0]=="--online",test?args[3]:null,(n,m)=>{});
            return 0;
        }
        catch (Exception e) {Console.Error.WriteLine(e.Message);return 1;}
    }
}
