using System;
using System.IO;
using System.Net;

// Run against the same retry code as Setup.exe, without network access.
internal static class SetupNetwork
{
    static int Main()
    {
        int calls=0, reminders=0;
        int result=SetupImages.Retry<int>(delegate {
            if (++calls<3) throw new WebException("timeout",WebExceptionStatus.Timeout);
            return 42;
        }, message=>++reminders);
        if (result!=42 || calls!=3 || reminders!=2) return 1;

        calls=0;
        try {
            SetupImages.Retry<int>(delegate {
                ++calls;
                throw new WebException("certificate",WebExceptionStatus.TrustFailure);
            }, message=>++reminders);
            return 2;
        }
        catch (WebException e) {
            if (calls!=1 || !SetupImages.NetworkError(e).Contains("TrustFailure")) return 3;
        }
        try {
            SetupImages.Retry<int>(delegate {
                throw new InvalidDataException("bad digest");
            }, message=>++reminders);
            return 4;
        }
        catch (InvalidDataException) { if (reminders!=2) return 5; }
        Console.WriteLine("PASS transient download retries, terminal trust and integrity failures");
        return 0;
    }
}
