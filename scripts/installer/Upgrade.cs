using System;
using System.Collections.Generic;
using System.IO;
using Microsoft.Win32;

// In-place upgrades are for the public installer only. Keep the offline
// package's clean-install contract and never import a user's save elsewhere.
internal sealed partial class OnlineSetup
{
    const string InstallKey=@"HKEY_CURRENT_USER\Software\Eng-Ahmet\TMNT2";
    const string Stamp=@"build\updates\base.txt";
    const string PreviewStamp=@"build\updates\preview.txt";
    static string FolderName { get {return Preview?"TMNT2-Preview":"TMNT2-QHD";} }

    static bool IsInstallation(string path)
    {
        if (Embedded || String.IsNullOrWhiteSpace(path)) return false;
        try
        {
            if (!Path.IsPathRooted(path.Trim())) return false;
            string root=Path.GetFullPath(path.Trim());
            return !root.StartsWith(@"\\") && Directory.Exists(root) &&
                (!Preview || (File.Exists(Path.Combine(root,PreviewStamp)) && !File.Exists(Path.Combine(root,Stamp)))) &&
                !Directory.Exists(Path.Combine(root,".git")) && !File.Exists(Path.Combine(root,".git")) &&
                !File.Exists(Path.Combine(root,"CMakeLists.txt")) &&
                Directory.Exists(Path.Combine(root,"game")) &&
                File.Exists(Path.Combine(root,"run_tmnt2.bat")) &&
                File.Exists(Path.Combine(root,@"scripts\lan.ps1")) &&
                (File.Exists(Path.Combine(root,@"bin\win\d3d9\release\TMNT2.exe")) ||
                 File.Exists(Path.Combine(root,Stamp)));
        }
        catch (Exception) { return false; } // The destination may still be typed.
    }

    static string BrowseDestination(string selected)
    {
        if (IsInstallation(selected)) return selected;
        if (String.Equals(Path.GetFileName(selected),"game",StringComparison.OrdinalIgnoreCase) &&
            IsInstallation(Path.GetDirectoryName(selected))) return Path.GetDirectoryName(selected);
        return Path.Combine(selected,FolderName);
    }

    static string SuggestedFolder()
    {
        string beside=Path.GetDirectoryName(Self.Location);
        if (IsInstallation(beside)) return beside;
        if (!Embedded && !Preview)
        {
            try
            {
                string last=Registry.GetValue(InstallKey,"InstallDir",null) as string;
                if (IsInstallation(last)) return last;
            }
            catch (Exception) { } // Remembering the destination is optional.
        }
        string home=Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData),FolderName);
        if (!Embedded && !Preview && !IsInstallation(home))
        {
            // Older versions remembered custom locations only through the shortcut.
            try
            {
                string link=Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.DesktopDirectory),"TMNT 2 QHD.lnk");
                if (File.Exists(link))
                {
                    dynamic shell=Activator.CreateInstance(Type.GetTypeFromProgID("WScript.Shell",true));
                    string path=shell.CreateShortcut(link).TargetPath;
                    string root=Path.GetDirectoryName(path);
                    if (IsInstallation(root)) return root;
                }
            }
            catch (Exception) { } // Windows Script Host may be unavailable.
        }
        string target=home;
        for (int i=2; (Directory.Exists(target) || File.Exists(target)) && !IsInstallation(target); ++i)
            target=home+"-"+i;
        return target;
    }

    // Only inspect paths touched by setup. Never traverse saves or user folders.
    static string CheckedPath(string root,string relative)
    {
        string path=Path.GetFullPath(Path.Combine(root,relative));
        for (string part=path;part!=null;part=Path.GetDirectoryName(part))
        {
            try
            {
                if ((File.GetAttributes(part)&FileAttributes.ReparsePoint)!=0)
                    throw new IOException(T("Choose a local folder without links.","اختر مجلدًا محليًا بلا روابط رمزية."));
            }
            catch (FileNotFoundException) { }
            catch (DirectoryNotFoundException) { }
        }
        return path;
    }

    static FileStream LockInstallation(string target)
    {
        CheckGameClosed(target);
        string path=CheckedPath(target,@"build\updates\check.lock");
        Directory.CreateDirectory(Path.GetDirectoryName(path));
        try { return File.Open(path,FileMode.OpenOrCreate,FileAccess.ReadWrite,FileShare.None); }
        catch (IOException) { throw new IOException(T("An update is already running. Retry shortly.",
            "هناك تحديث قيد التشغيل. أعد المحاولة بعد قليل.")); }
    }

    static void CheckVersion(string target,Attachment release)
    {
        if (release==null) return;
        var incoming=new Version(release.Tag.Substring(1));
        foreach (string name in new[]{Stamp,@"build\updates\current\release.txt"})
        {
            string path=CheckedPath(target,name);
            if (!File.Exists(path)) continue;
            using (var file=File.OpenText(path))
            {
                string tag=file.ReadLine(),digest=file.ReadLine();
                Version local;
                if (String.IsNullOrEmpty(tag) || tag[0]!='v' || !Version.TryParse(tag.Substring(1),out local) ||
                    digest==null || digest.Length!=64) continue;
                if (local>incoming || (local==incoming &&
                    !String.Equals(digest,release.digest.Substring(7),StringComparison.OrdinalIgnoreCase)))
                    throw new IOException(T("The installed release is newer or has a different checksum. Check GitHub and retry.",
                        "الإصدار المثبّت أحدث أو له بصمة مختلفة. تحقّق من الإصدار على GitHub وأعد المحاولة."));
            }
        }
    }

    static bool CheckExistingData(string target,Action<int,string> progress)
    {
        bool missing=false;
        progress(14,T("Verifying installed game data","جارٍ التحقق من بيانات اللعبة المثبّتة"));
        foreach (var item in Data)
        {
            if (!CoreFile(item.Key)) continue;
            string file=CheckedPath(target,item.Key);
            if (!File.Exists(file)) { missing=true; continue; }
            using (var src=File.OpenRead(file))
                if (Hash(src)!=item.Value) throw new InvalidDataException(item.Key+
                    T(" differs from the supported game data. Choose a new folder to keep this copy intact.",
                      " يختلف عن بيانات اللعبة المدعومة. اختر مجلدًا جديدًا للاحتفاظ بالنسخة الحالية."));
        }
        return missing;
    }

    static bool SameFile(string staged,string live)
    {
        if (new FileInfo(staged).Length!=new FileInfo(live).Length) return false;
        using (var a=File.OpenRead(staged))
        using (var b=File.OpenRead(live)) return Hash(a)==Hash(b);
    }

    static void CheckGameClosed(string target)
    {
        foreach (string name in new[]{"TMNT2.exe","game/TMNT2_HD.exe","build/kora-target/release/tmnt-lan.exe","build/kora-target/release/tmnt-session.exe"})
        {
            string live=CheckedPath(target,name);
            if (!File.Exists(live)) continue;
            try { using (File.Open(live,FileMode.Open,FileAccess.ReadWrite,FileShare.None)) { } }
            catch (IOException) { throw new IOException(T("Close the game and multiplayer, then retry.",
                "أغلق اللعبة واللعب الجماعي ثم أعد المحاولة.")); }
        }
    }

    static void ApplyUpgrade(string stage,string target)
    {
        string backup=Path.Combine(target,@"build\updates\backup-"+Guid.NewGuid().ToString("N"));
        var changes=new List<string>();
        // Preflight every destination before the first move. Files only
        // created to fill a gap must never replace existing retail data.
        foreach (string path in created)
        {
            string name=path.Substring(stage.Length+1).Replace('\\','/');
            string live=CheckedPath(target,name);
            if (Directory.Exists(live)) throw new IOException(T("A folder blocks the update   ","يوجد مجلد يمنع التحديث   ")+name);
            if (File.Exists(live))
            {
                if (name==SetupFiles.Config || SetupFiles.IsMovie(name)) continue;
                if (Data.ContainsKey(name) && CoreFile(name))
                    throw new IOException(T("Game data changed. Retry setup.","تغيرت بيانات اللعبة. أعد تشغيل المثبّت."));
                if (SameFile(path,live)) continue;
            }
            changes.Add(name);
        }
        CheckGameClosed(target);

        // All staged files are verified. Commit the release stamp last.
        var undo=new Stack<Action>();
        try
        {
            foreach (string name in changes)
            {
                string staged=Path.Combine(stage,name),live=CheckedPath(target,name);
                Directory.CreateDirectory(Path.GetDirectoryName(live));
                if (File.Exists(live))
                {
                    if ((Data.ContainsKey(name) && name!=SetupImages.Name) || name==SetupFiles.Config || SetupFiles.IsMovie(name))
                        throw new IOException(T("Game data changed. Retry setup.","تغيرت بيانات اللعبة. أعد تشغيل المثبّت."));
                    string old=CheckedPath(backup,name);
                    Directory.CreateDirectory(Path.GetDirectoryName(old));
                    File.Move(live,old);
                    undo.Push(()=>File.Move(old,live));
                }
                File.Move(staged,live);
                undo.Push(()=>File.Move(live,staged));
            }
        }
        catch
        {
            bool restored=true;
            while (undo.Count!=0)
                try { undo.Pop()(); } catch (Exception) { restored=false; }
            if (!restored) throw new IOException(T("Restore the previous files from   ","استعد الملفات السابقة من   ")+backup);
            throw;
        }
    }

    // Remove only files created by this invocation and their empty stage directories.
    static void CleanStage(string stage)
    {
        foreach (string path in created)
        {
            try
            {
                File.Delete(path);
                for (string dir=Path.GetDirectoryName(path);dir!=null && dir.StartsWith(stage+"\\",StringComparison.OrdinalIgnoreCase);dir=Path.GetDirectoryName(dir))
                    Directory.Delete(dir,false);
            }
            catch (IOException) { }
            catch (UnauthorizedAccessException) { }
        }
        try { Directory.Delete(stage,false); }
        catch (IOException) { }
        catch (UnauthorizedAccessException) { }
    }
}
