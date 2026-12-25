// Retail importer, single-file internet setup or the older offline bundle.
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
using Microsoft.Win32;

internal sealed partial class OnlineSetup : Form
{
    static string T(string en,string ar) { return EditionBrand.T(en,ar); }
    const string Asset = "TMNT2-Update.zip";
    const long Limit = 128L*1024*1024;
    static readonly Assembly Self=Assembly.GetExecutingAssembly();
    static readonly bool Embedded=Self.GetManifestResourceInfo("Seed")!=null;
    static readonly bool Preview=Self.GetManifestResourceInfo("Preview")!=null;
    static readonly Dictionary<string,string> Data=new Dictionary<string,string>(StringComparer.OrdinalIgnoreCase);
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
    static void Copy(Stream input,Stream output,long size,Action<long> report=null)
    {
        byte[] buffer=new byte[65536];
        int n;
        while ((n=input.Read(buffer,0,buffer.Length))>0)
        {
            if ((size-=n)<0) throw new InvalidDataException(T("The download exceeds its expected size.","حجم التنزيل أكبر من الحجم المتوقع"));
            output.Write(buffer,0,n);
            if (report!=null) report(output.Position);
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
            req.Timeout=30000;
            req.ReadWriteTimeout=60000;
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
    // The large, versioned data package is independent of the nine-file code update.
    // Pin it at build time, then check the five required files again before deployment.
    const string DataTag="data-v1";
    const string DataDigest="5C89F1B0B918C9E657D40DFD699245D383606CF314414988257E44830A780EA9";
    const long DataSize=199921043;
    static Stream DownloadData(string stage,Action<int,string> progress)
    {
        if (new DriveInfo(Path.GetPathRoot(stage)).AvailableFreeSpace<1073741824L+DataSize)
            throw new IOException(T("Free at least 1.2 GiB and try again.","وفّر مساحة 1.2 جيجابايت على الأقل وأعد المحاولة."));
        string msg=T("Downloading game data","جارٍ تنزيل بيانات اللعبة");
        progress(14,msg);
        Directory.CreateDirectory(stage);
        var input=new FileStream(Path.Combine(stage,"payload.tmp"),FileMode.CreateNew,FileAccess.ReadWrite,
            FileShare.None,65536,FileOptions.DeleteOnClose);
        try
        {
            var uri=new Uri("https://github.com/"+Repo+"/releases/download/"+DataTag+"/TMNT2-GameData.zip");
            using (var response=Fetch(uri))
            using (var src=response.GetResponseStream())
            {
                if (response.ContentLength>=0 && response.ContentLength!=DataSize)
                    throw new InvalidDataException(T("Unexpected game download.","استجابة غير متوقعة عند تنزيل بيانات اللعبة."));
                int last=-1;
                Copy(src,input,DataSize,bytes=>{
                    int percent=(int)(bytes*100/DataSize);
                    if (percent!=last) {last=percent; progress(14+percent*26/100,msg+"   "+percent+"%");}
                });
            }
            progress(41,T("Verifying game data","جارٍ التحقق من بيانات اللعبة"));
            input.Position=0;
            if (Hash(input)!=DataDigest)
                throw new InvalidDataException(T("Game data failed verification.","فشل التحقق من سلامة بيانات اللعبة."));
            input.Position=0;
            return input;
        }
        catch
        {
            input.Dispose();
            throw;
        }
    }

    static List<string> created=new List<string>();
    static void Write(string stage,string name,Stream src,string expected,long size=-1)
    {
        // Paths come from compiled lists or the validated image path pattern.
        var path=Path.Combine(stage,name);
        Directory.CreateDirectory(Path.GetDirectoryName(path));
        using (var f=new FileStream(path,FileMode.CreateNew,FileAccess.ReadWrite,FileShare.None))
        {
            created.Add(path);
            if (size>=0) { Copy(src,f,size); return; }
            long limit=SetupFiles.IsMovie(name)?SetupFiles.MovieLimit:512L*1024*1024;
            byte[] block=new byte[65536];
            int n;
            while ((n=src.Read(block,0,block.Length))>0)
            {
                if (f.Length+n>limit) throw new InvalidDataException(T("Invalid installation file size.","حجم ملف التثبيت غير صالح"));
                f.Write(block,0,n);
            }
            f.Position=0;
            if (expected!=null && Hash(f)!=expected)
            {
                if (!Embedded && Data.ContainsKey(name) && CoreFile(name))
                    throw new InvalidDataException(name+T(" is incompatible. Run Setup.exe without an import path.",
                        " غير متوافق. شغّل Setup.exe دون تحديد مصدر للاستيراد."));
                throw new InvalidDataException(T("File verification failed   ","فشل التحقق من سلامة الملف   ")+name);
            }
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
    // Expand only the verified image package, following scripts/assets/images.ps1.
    static void ExtractImages(string stage)
    {
        const string pattern=@"\A(assets/(hd|portraits|materials|training)/([\w-]+/)*[\w-]+\.png(\.rgba)?|assets/hd/manifest\.json|data/portraits/[\w-]+\.jpg)\z";
        using (var zip=ZipFile.OpenRead(Path.Combine(stage,SetupImages.Name)))
        {
            long remaining=512L*1024*1024;
            if (zip.Entries.Count==0) throw new InvalidDataException(T("Empty image bundle.","أرشيف الصور فارغ."));
            foreach (var e in zip.Entries)
            {
                if (!System.Text.RegularExpressions.Regex.IsMatch(e.FullName,pattern) ||
                    e.Length<0 || e.Length>remaining)
                    throw new InvalidDataException(T("Invalid image entry.","ملف غير صالح في أرشيف الصور."));
                remaining-=e.Length;
                using (var src=e.Open()) Write(stage,e.FullName,src,null,e.Length);
            }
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
    static bool CoreFile(string name)
    {
        return name!=SetupImages.Name && name!=SetupFiles.Config && !SetupFiles.IsMovie(name);
    }

    static void CheckSource(string source)
    {
        if (Directory.Exists(source)) {
            foreach (string name in Data.Keys)
                if (CoreFile(name) && !File.Exists(DataPath(source,name)))
                    throw new IOException(T("Missing game file   ","ملف لعبة مفقود   ")+name);
            return;
        }
        if (!File.Exists(source) || !String.Equals(Path.GetExtension(source),".zip",StringComparison.OrdinalIgnoreCase))
            throw new IOException(T("Invalid source folder or ZIP file.","مجلد المصدر أو الأرشيف غير صالح."));
    }

    // Only read fixed filenames relative to a single TMNT.DAT. Archive paths
    // are never used as destination names, including for nested retail ZIPs.
    static Dictionary<string,ZipArchiveEntry> IndexArchive(ZipArchive zip)
    {
        var entries=new Dictionary<string,ZipArchiveEntry>(StringComparer.OrdinalIgnoreCase);
        string prefix=null;
        foreach (var e in zip.Entries)
        {
            string path=e.FullName.Replace('\\','/');
            if (!path.Equals("TMNT.DAT",StringComparison.OrdinalIgnoreCase) &&
                !path.EndsWith("/TMNT.DAT",StringComparison.OrdinalIgnoreCase)) continue;
            if (prefix!=null || path.StartsWith("/") || path.Contains(":") || ("/"+path).Contains("/../"))
                throw new InvalidDataException(T("Choose a ZIP containing one game folder.","اختر أرشيفًا به مجلد لعبة واحد."));
            prefix=path.Substring(0,path.Length-"TMNT.DAT".Length);
        }
        if (prefix==null) throw new InvalidDataException(T("Missing game file   ","ملف لعبة مفقود   ")+"TMNT.DAT");
        string root=prefix.EndsWith("game/",StringComparison.OrdinalIgnoreCase)?prefix.Substring(0,prefix.Length-5):prefix;
        long remaining=768L*1024*1024;
        foreach (var e in zip.Entries)
        {
            string path=e.FullName.Replace('\\','/');
            string key;
            if (path.Equals(root+SetupImages.Name,StringComparison.OrdinalIgnoreCase)) key=SetupImages.Name;
            else if (path.StartsWith(prefix,StringComparison.OrdinalIgnoreCase)) key="game/"+path.Substring(prefix.Length);
            else continue;
            if (!Data.ContainsKey(key) && !SetupFiles.IsMovie(key)) continue;
            if (!Embedded && key.Equals(SetupFiles.Config,StringComparison.OrdinalIgnoreCase)) continue;
            bool movie=SetupFiles.IsMovie(key);
            if (entries.ContainsKey(key) || e.Length<0 || e.Length>(movie?SetupFiles.MovieLimit:remaining))
                throw new InvalidDataException(T("Duplicate data or unexpected file size.","بيانات متكررة أو بحجم غير متوقع"));
            entries.Add(key,e);
            if (!movie) remaining-=e.Length;
        }
        foreach (string key in Data.Keys)
            if ((Embedded || CoreFile(key)) && !entries.ContainsKey(key))
                throw new InvalidDataException(T("Missing game file   ","ملف لعبة مفقود   ")+key);
        return entries;
    }

    static void ImportMovies(string stage,string source,Dictionary<string,ZipArchiveEntry> entries,string existing)
    {
        foreach (string name in SetupFiles.Movies)
        {
            if (existing!=null && File.Exists(CheckedPath(existing,name))) continue;
            ZipArchiveEntry entry=null;
            string path=entries==null?DataPath(source,name):null;
            if (entries!=null) entries.TryGetValue(name,out entry);
            long size=entry!=null?entry.Length:File.Exists(path)?new FileInfo(path).Length:0;
            if (size>SetupFiles.MovieLimit || new DriveInfo(Path.GetPathRoot(stage)).AvailableFreeSpace<size+256L*1024*1024)
                throw new IOException(T("Check movie size and free space   ","تحقق من حجم ملف الفيديو والمساحة المتاحة   ")+name);
            // Empty placeholders are only created in the new copy when a volume is absent.
            using (var src=entry!=null?entry.Open():size>0?(Stream)File.OpenRead(path):Stream.Null)
                Write(stage,name,src,null,size);
        }
    }

    static string Install(string dest,string source,bool online,string test,Action<int,string> progress)
    {
        string target=Path.GetFullPath(dest.Trim()).TrimEnd('\\','/');
        bool upgrade=IsInstallation(target);
        if (target.Length<4 || target.Length>155 || target.StartsWith(@"\\") ||
            target.IndexOfAny(new char[]{'%','!'})>=0 || (Directory.Exists(target) && !upgrade) || File.Exists(target))
            throw new IOException(Embedded?T("Choose a new local folder.","اختر مجلدًا محليًا جديدًا."):
                T("Choose a new local folder or the Expanded Edition folder containing run_tmnt2.bat.",
                  "اختر مجلدًا محليًا جديدًا أو مجلد النسخة المعدّلة الذي يحتوي على run_tmnt2.bat."));
        CheckedPath(target,"");
        using (upgrade?LockInstallation(target):null)
            return Prepare(target,source,online,test,progress,upgrade);
    }

    static string Prepare(string target,string source,bool online,string test,Action<int,string> progress,bool upgrade)
    {
        if (new DriveInfo(Path.GetPathRoot(target)).AvailableFreeSpace<1073741824L)
            throw new IOException(T("At least 1 GiB of free space is required.","يلزم توفير جيجابايت واحدة على الأقل"));
        source=source.Trim().Trim('"');
        bool automatic=!Embedded && source.Length==0;
        if (automatic && (!online || test!=null))
            throw new IOException(T("Internet setup requires an online installation.","يلزم الاتصال بالإنترنت للتثبيت."));
        if (upgrade && automatic) source=target;
        if (!Embedded && !automatic) CheckSource(source);
        var stage=target+".part-"+Guid.NewGuid().ToString("N");
        string result=T("Installed the included version offline.","تم تثبيت النسخة المدمجة بدون إنترنت");
        Stream patch=null;
        Attachment fetched=null;
        if (online)
        {
            progress(4,T("Checking GitHub for the latest release","جارٍ البحث عن آخر إصدار على GitHub"));
            try
            {
                var a=SetupImages.Retry(Latest,msg=>progress(4,msg));
                if (a!=null)
                {
                    progress(12,Preview?T("Checking the local preview","جارٍ فحص النسخة التجريبية المحلية"):
                        T("Downloading and verifying the update","جارٍ تنزيل التحديث والتحقق من سلامته"));
                    patch=Preview?Self.GetManifestResourceStream("Preview"):
                        SetupImages.Retry(()=>Download(a),msg=>progress(12,msg));
                    fetched=a;
                    result=Preview?T("Local preview installed.","تم تثبيت النسخة التجريبية المحلية."):
                        T("Installed the latest GitHub release.","تم تثبيت آخر إصدار من GitHub");
                }
                else result=T("No update is available. Installed the included version.","لا يوجد تحديث متاح. تم تثبيت النسخة المدمجة");
            }
            catch (WebException error)
            {
                if (!Embedded) throw new IOException(SetupImages.NetworkError(error),error);
                result=T("GitHub was unavailable. Installed the included version.","تعذّر الوصول للإصدار العام. تم تثبيت النسخة المدمجة");
            }
        }
        if (test!=null) patch=File.OpenRead(test);
        if (!Embedded && patch==null) throw new IOException(T("No compatible public release is available.","لا يوجد إصدار عام مناسب للتنزيل"));
        created.Clear();
        try
        {
            if (upgrade) CheckVersion(target,fetched);
            bool missing=!upgrade || CheckExistingData(target,progress);
            using (var seed=Embedded?Self.GetManifestResourceStream("Seed"):automatic && missing?
                SetupImages.Retry(()=>DownloadData(stage,progress),msg=>progress(14,msg)):File.Exists(source)?File.OpenRead(source):null)
            using (var zip=seed==null?null:new ZipArchive(seed,ZipArchiveMode.Read))
            {
                var entries=zip==null?null:IndexArchive(zip);
                // Verify the required data before installing code. Ignore old binaries and saves.
                int i=0;
                foreach (var item in Data)
                {
                    if (item.Key==SetupImages.Name || (!Embedded && !CoreFile(item.Key))) continue;
                    if (upgrade && File.Exists(Path.Combine(target,item.Key))) continue;
                    progress(42+19*i++/Data.Count,T("Checking game data   ","جارٍ التحقق من بيانات اللعبة   ")+item.Key);
                    using (var src=entries!=null?entries[item.Key].Open():File.OpenRead(DataPath(source,item.Key)))
                        Write(stage,item.Key,src,item.Value);
                }
                if (!Embedded)
                {
                    progress(62,T("Preparing QHD settings and copying available movies","جارٍ إعداد دقة QHD ونسخ ملفات الفيديو المتاحة"));
                    if (!upgrade || !File.Exists(CheckedPath(target,SetupFiles.Config))) SetupFiles.WriteConfig(stage,created);
                    ImportMovies(stage,source,entries,upgrade?target:null);
                }
                string images=SetupImages.Name;
                string expected=Data[images];
                string local=upgrade?CheckedPath(target,images):zip==null?DataPath(source,images):null;
                ZipArchiveEntry entry=null;
                if (entries!=null) entries.TryGetValue(images,out entry);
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
                if (fetched!=null)
                {
                    progress(84,T("Extracting game images","جارٍ فك ضغط صور اللعبة"));
                    ExtractImages(stage);
                }
                progress(90,T("Preparing the launcher and multiplayer","جارٍ تجهيز المشغّل واللعب الجماعي"));
                if (patch!=null) Update(stage,patch,test!=null || Preview);
                else if (Embedded) foreach (var item in Code)
                    using (var src=zip.GetEntry(item.Key).Open()) Write(stage,item.Key,src,item.Value);
                else throw new InvalidDataException(T("A verified GitHub update is required.","يلزم تحديث موثّق من GitHub"));
            }
            SetupFiles.InstallLaunchers(stage,created);
            if (fetched!=null)
            {
                string state=Path.Combine(stage,@"build\updates");
                Directory.CreateDirectory(state);
                // A local preview records only the last stable version it supersedes.
                string stamp=Path.Combine(stage,Preview?PreviewStamp:Stamp);
                created.Add(stamp);
                File.WriteAllLines(stamp,new[]{fetched.Tag,fetched.digest.Substring(7)});
            }
            if (upgrade)
            {
                progress(96,T("Updating your installation","جارٍ تحديث النسخة المثبّتة"));
                ApplyUpgrade(stage,target);
                return T("Update complete. Your saves and settings are ready.","اكتمل التحديث مع الاحتفاظ بالحفظ والإعدادات.");
            }
            Directory.Move(stage,target);
            return result;
        }
        finally
        {
            if (patch!=null) patch.Dispose();
            if (Directory.Exists(stage)) CleanStage(stage);
        }
    }
    readonly TextBox folder=new TextBox();
    readonly CheckBox online=new CheckBox(), shortcut=new CheckBox();
    readonly Label state=new Label(), destinationLabel=new Label(), downloadLabel=new Label();
    readonly Button go=new Button(), pickFolder=new Button();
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
                d.Description=T("Choose where to install the game","اختر مكان تثبيت اللعبة");
                if (d.ShowDialog()==DialogResult.OK)
                    box.Text=BrowseDestination(d.SelectedPath);
            }
        };
    }
    void Hint()
    {
        bool upgrade=installed==null && IsInstallation(folder.Text);
        go.Text=installed!=null?T("Play","تشغيل اللعبة"):upgrade?T("Update","تحديث"):T("Install","تثبيت");
        if (installed!=null)
            state.Text=shortcutFailed?T("Installed. Open TMNT2.exe in your game folder. The shortcut could not be created.",
                "اكتمل التثبيت وتعذر إنشاء الاختصار. افتح TMNT2.exe من مجلد اللعبة."):
                T("Installation complete. The game is ready.","اكتمل التثبيت. اللعبة جاهزة للتشغيل.");
        else if (upgrade)
            state.Text=T("Close the game, then choose Update. Your saves and settings will stay in this folder.",
                "أغلق اللعبة ثم اضغط تحديث. ستبقى ملفات الحفظ والإعدادات في هذا المجلد.");
        else if (Preview)
            state.Text=T("This test build uses a separate folder. Windows may block unsigned apps.",
                "تُثبّت نسخة الاختبار في مجلد منفصل. قد يمنع Windows تشغيل التطبيقات غير الموقّعة.");
        else if (Embedded)
            state.Text=T("All game data is included. You can install offline.","كل بيانات اللعبة مدمجة. يمكنك التثبيت دون إنترنت.");
        else
            state.Text=T("Choose Install to set up the game. No existing game folder is needed.",
                "اضغط تثبيت لتجهيز اللعبة. لا تحتاج إلى نسخة سابقة أو مجلد للعبة الأصلية.");
    }
    OnlineSetup()
    {
        StartPosition=FormStartPosition.CenterScreen;
        FormBorderStyle=FormBorderStyle.FixedDialog; MaximizeBox=false;
        Font=new Font("Segoe UI",10.5f);
        ForeColor=Color.WhiteSmoke;
        ClientSize=new Size(630,334);
        var title=new Label{Font=new Font("Segoe UI",16,FontStyle.Bold),ForeColor=Color.FromArgb(179,249,75)};
        Place(title,22,17,422,42);
        Place(destinationLabel,26,64,578,25);
        PathRow(folder,pickFolder,94,SuggestedFolder());
        folder.TextChanged+=delegate { Hint(); };
        if (Embedded) Place(online,26,138,580,28);
        else {
            downloadLabel.ForeColor=Color.FromArgb(153,219,253);
            Place(downloadLabel,26,138,578,26);
        }
        online.Checked=true;
        state.TextAlign=ContentAlignment.MiddleLeft;
        Place(state,26,168,578,48);
        Place(bar,26,220,578,10);
        Place(shortcut,26,262,350,32);
        shortcut.Checked=true;
        Place(go,414,253,190,52);
        foreach (Control c in Controls) if (c is Button) {
            c.BackColor=c==go?Color.FromArgb(179,249,75):Color.FromArgb(42,72,93);
            c.ForeColor=c==go?Color.FromArgb(8,21,37):Color.White;
            ((Button)c).FlatStyle=FlatStyle.Flat;
            ((Button)c).FlatAppearance.BorderSize=0;
        }
        var language=EditionBrand.Apply(this,Repo,delegate {
            Text=T("TMNT 2   /   Expanded Edition Setup","TMNT 2   /   تثبيت النسخة المعدّلة");
            title.Text=Preview?T("TMNT 2   /   LOCAL PREVIEW","TMNT 2   /   نسخة تجريبية محلية"):
                Embedded?T("TMNT 2   /   FULL SETUP","TMNT 2   /   التثبيت الكامل"):
                T("TMNT 2   /   ONLINE SETUP","TMNT 2   /   التثبيت عبر الإنترنت");
            foreach (Control c in new Control[]{destinationLabel,online,downloadLabel,shortcut,state})
                c.RightToLeft=EditionBrand.Direction;
            destinationLabel.Text=Embedded?T("New installation folder","مجلد التثبيت الجديد"):
                T("Installation or update folder","مجلد التثبيت أو التحديث");
            pickFolder.Text=T("Browse","تصفح");
            online.Text=T("Download the latest update from GitHub during setup","تنزيل آخر تحديث من GitHub أثناء التثبيت");
            downloadLabel.Text=T("Internet required. Setup checks existing files and downloads what you need.",
                "يلزم الاتصال بالإنترنت. يفحص المثبّت الملفات الموجودة وينزّل ما تحتاج إليه.");
            shortcut.Text=T("Create a desktop shortcut","إنشاء اختصار على سطح المكتب");
            Hint();
        });
        ActiveControl=go;
        AcceptButton=go;
        job.WorkerReportsProgress=true;
        job.ProgressChanged+=delegate(object o,ProgressChangedEventArgs e) {bar.Value=e.ProgressPercentage; state.Text=(string)e.UserState;};
        job.DoWork+=delegate(object o,DoWorkEventArgs e) {
            var args=(string[])e.Argument;
            e.Result=Install(args[0],"",args[1]=="yes",null,(n,msg)=>job.ReportProgress(n,msg));
            installed=Path.GetFullPath(args[0].Trim());
        };
        job.RunWorkerCompleted+=delegate(object o,RunWorkerCompletedEventArgs e) {
            language.Enabled=go.Enabled=true;
            if (e.Error!=null) {
                state.Text=EditionBrand.Error(e.Error); bar.Value=0;
                pickFolder.Enabled=shortcut.Enabled=folder.Enabled=true; online.Enabled=Embedded; return;
            }
            bar.Value=100; state.Text=(string)e.Result; go.Text=T("Play","تشغيل اللعبة");
            if (!Embedded && !Preview)
            {
                try { Registry.SetValue(InstallKey,"InstallDir",installed); }
                catch (Exception) { } // The installation works without a remembered path.
            }
            if (shortcut.Checked)
            {
                try { CreateShortcut(installed,Environment.GetFolderPath(Environment.SpecialFolder.DesktopDirectory)); }
                catch (Exception) {shortcutFailed=true; Hint();}
            }
        };
        go.Click+=delegate {
            if (installed!=null) {
                try
                {
                    Process.Start(new ProcessStartInfo(Path.Combine(installed,"TMNT2.exe")) {WorkingDirectory=installed,UseShellExecute=true});
                    Close();
                }
                catch (Win32Exception error)
                {
                    string message=T("Windows could not start TMNT2.exe. Check Windows Security > Protection history.",
                        "تعذّر تشغيل TMNT2.exe. راجع سجل الحماية في أمن Windows.");
                    MessageBox.Show(this,message+Environment.NewLine+error.Message+" ("+error.NativeErrorCode+")",
                        Text,MessageBoxButtons.OK,MessageBoxIcon.Warning);
                }
                return;
            }
            language.Enabled=pickFolder.Enabled=go.Enabled=shortcut.Enabled=folder.Enabled=online.Enabled=false;
            job.RunWorkerAsync(new[]{folder.Text,online.Checked?"yes":"no"});
        };
        FormClosing+=delegate(object s,FormClosingEventArgs e) {e.Cancel=job.IsBusy;};
    }
    static void CreateShortcut(string installed,string desktop)
    {
        if (String.IsNullOrEmpty(desktop)) throw new DirectoryNotFoundException();
        string name=Path.Combine(desktop,Preview?"TMNT 2 Preview":"TMNT 2 QHD");
        var link=name+".lnk";
        for (int i=2;File.Exists(link);++i)
        {
            try
            {
                string path=SetupShortcut.Read(link)[0];
                if (String.Equals(path,Path.Combine(installed,"TMNT2.exe"),StringComparison.OrdinalIgnoreCase) ||
                    String.Equals(path,Path.Combine(installed,"run_tmnt2.bat"),StringComparison.OrdinalIgnoreCase)) break;
            }
            catch (System.Runtime.InteropServices.COMException) { }
            catch (ArgumentException) { }
            catch (IOException) { }
            catch (UnauthorizedAccessException) { }
            link=name+" ("+i+").lnk";
        }
        SetupShortcut.Write(link,Path.Combine(installed,"TMNT2.exe"));
    }
    [STAThread] static int Main(string[] args)
    {
        if (args.Length==0) {Application.EnableVisualStyles();Application.Run(new OnlineSetup());return 0;}
        try
        {
            bool test=args[0]=="--test" && args.Length==4;
            bool web=args[0]=="--online" && (args.Length==2 || args.Length==3);
            if (!test && !web && !(args.Length==2 && args[0]=="--offline")) return 2;
            string source=args.Length>=3?args[2]:"";
            Install(args[1],source,web,test?args[3]:null,(n,m)=>{});
            return 0;
        }
        catch (Exception e) {Console.Error.WriteLine(e.Message);return 1;}
    }
}
