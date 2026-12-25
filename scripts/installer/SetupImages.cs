using System;
using System.IO;
using System.Net;
using System.Security.Cryptography;

// Only the tracked image bundle can be recovered. The expected digest is
// compiled into the installer, independent of the download response.
internal static class SetupImages
{
    internal const string Name="archives/runtime-images.zip";
    const long Limit=128L*1024*1024;

    internal static string NetworkError(WebException error)
    {
        string code=error.Data["HTTP"] as string ?? error.Status.ToString();
        return EditionBrand.T("GitHub download failed. Check your connection and retry.",
            "تعذّر التنزيل من GitHub. تحقق من اتصالك وأعد المحاولة.")+" ("+code+")";
    }

    internal static T Retry<T>(Func<T> operation,Action<string> progress)
    {
        for (int attempt=1;;attempt++)
        {
            try { return operation(); }
            catch (WebException e)
            {
                var res=e.Response as HttpWebResponse;
                int status=res==null?0:(int)res.StatusCode;
                if (res!=null) e.Data["HTTP"]="HTTP "+status;
                bool temporary=status==408 || status==429 || status>=500 ||
                    e.Status==WebExceptionStatus.Timeout || e.Status==WebExceptionStatus.ConnectFailure ||
                    e.Status==WebExceptionStatus.ConnectionClosed || e.Status==WebExceptionStatus.ReceiveFailure ||
                    e.Status==WebExceptionStatus.NameResolutionFailure;
                if (e.Response!=null) e.Response.Dispose();
                if (!temporary || attempt>=3) throw;
            }
            catch (IOException e)
            {
                // Retry a dropped network stream, never a digest or local disk error.
                if (attempt>=3 || !(e.InnerException is System.Net.Sockets.SocketException)) throw;
            }
            progress(EditionBrand.T("Connection interrupted. Retrying","انقطع الاتصال. جارٍ إعادة المحاولة")+" "+(attempt+1)+"/3");
            System.Threading.Thread.Sleep(1000*attempt);
        }
    }

    internal static bool Matches(string path,string expected)
    {
        if (!File.Exists(path) || new FileInfo(path).Length>Limit) return false;
        using (var file=File.OpenRead(path))
        using (var alg=SHA256.Create())
            return BitConverter.ToString(alg.ComputeHash(file)).Replace("-","")==expected;
    }

    internal static void Download(string output,string repo,string version,string expected,Action<string> progress)
    {
        string url="https://raw.githubusercontent.com/"+repo+"/"+version+"/"+Name;
        string message=EditionBrand.T("Downloading game images from GitHub","جارٍ تنزيل صور اللعبة من GitHub");
        progress(message);
        Directory.CreateDirectory(Path.GetDirectoryName(output));
        using (var file=new FileStream(output,FileMode.CreateNew,FileAccess.Write,FileShare.None))
        {
            Retry(()=>{
                file.SetLength(0);
                var request=(HttpWebRequest)WebRequest.Create(url);
                request.UserAgent="TMNT2-Windows-Setup";
                request.AllowAutoRedirect=false;
                request.Timeout=30000;
                request.ReadWriteTimeout=60000;
                using (var response=(HttpWebResponse)request.GetResponse())
                using (var input=response.GetResponseStream())
                {
                    if (response.StatusCode!=HttpStatusCode.OK || response.ContentLength>Limit)
                        throw new InvalidDataException(EditionBrand.T("Unexpected image download.","استجابة غير متوقعة عند تنزيل الصور."));
                    byte[] buffer=new byte[65536];
                    int n,reported=0;
                    while ((n=input.Read(buffer,0,buffer.Length))>0)
                    {
                        if (file.Length+n>Limit)
                            throw new InvalidDataException(EditionBrand.T("Image download exceeds the size limit.","حجم تنزيل الصور أكبر من الحد المسموح."));
                        file.Write(buffer,0,n);
                        int mb=(int)(file.Length/(1024*1024));
                        if (mb>reported) { reported=mb; progress(message+"   "+mb+" MiB"); }
                    }
                }
                return true;
            },progress);
        }
        if (!Matches(output,expected))
            throw new InvalidDataException(EditionBrand.T("Image verification failed. Please retry.",
                "فشل التحقق من سلامة صور اللعبة. أعد المحاولة."));
    }
}
