param([string]$Source='build/roster-results',[switch]$Inspect)
$ErrorActionPreference='Stop'
Add-Type -AssemblyName System.Drawing
Add-Type -ReferencedAssemblies System.Drawing -TypeDefinition @'
using System;
using System.Drawing;
using System.Drawing.Imaging;
using System.Runtime.InteropServices;
public static class RosterImage {
    public static Rectangle Bounds(Bitmap b) {
        Rectangle canvas = new Rectangle(0,0,b.Width,b.Height);
        BitmapData d=b.LockBits(canvas,ImageLockMode.ReadOnly,PixelFormat.Format24bppRgb);
        int l=b.Width, r=-1, t=b.Height, bottom=-1;
        try {
            byte[] line=new byte[b.Width*3];
            for(int y=0;y<b.Height;y++){
                Marshal.Copy(IntPtr.Add(d.Scan0,y*d.Stride),line,0,line.Length);
                int start=b.Width, end=-1, n=0;
                for(int i=0;i<line.Length;i+=3){
                    if (line[i]+line[i+1]+line[i+2]<38) continue;
                    if(n++==0)start=i/3;
                    end=i/3;
                }
                if(n>1){l=Math.Min(l,start);r=Math.Max(r,end);t=Math.Min(t,y);bottom=y;}
            }
        }finally{b.UnlockBits(d);}
        return new Rectangle(l,t,r-l+1,bottom-t+1);
    }
}
'@
$atlas=New-Object Drawing.Bitmap 3840,3584
$g=[Drawing.Graphics]::FromImage($atlas)
$g.InterpolationMode=[Drawing.Drawing2D.InterpolationMode]::HighQualityBicubic
$g.Clear([Drawing.Color]::Black)
$issues=@()
foreach ($id in 12..86) {
    $file=Join-Path $Source "$id.bmp"
    if(!(Test-Path -LiteralPath $file)){$issues+="missing $id";continue}
    $image=[Drawing.Bitmap]::FromFile((Resolve-Path $file))
    try {
        $r=[RosterImage]::Bounds($image)
        if($r.Width -lt 32 -or $r.Height -lt 32){ $issues+="blank $id";continue }
        if($r.X -lt 2 -or $r.Y -lt 2 -or $r.Right -gt $image.Width-2 -or $r.Bottom -gt $image.Height-2){$issues+="clipped $id $r"}
        $ratio=[Math]::Min(356.0/$r.Width,418.0/$r.Height)
        $w=[int]($ratio*$r.Width)
        $h=[int]($ratio*$r.Height)
        $x=(($id-12)%10)*384+(384-$w)/2
        $y=[Math]::Floor(($id-12)/10)*448+(448-$h)/2
        $box=New-Object Drawing.Rectangle $x,$y,$w,$h
        $g.DrawImage($image,$box,$r,[Drawing.GraphicsUnit]::Pixel)
    }finally{$image.Dispose()}
}
$g.Dispose()
$small=New-Object Drawing.Bitmap $atlas,960,896
$small.Save((Join-Path (Resolve-Path $Source) 'contact.png'),[Drawing.Imaging.ImageFormat]::Png)
$small.Dispose()
if($issues.Count){$issues; if(!$Inspect){throw "Fix the listed captures first"}}
if(!$Inspect){
    $atlas.Save((Join-Path (Resolve-Path 'assets/training') 'roster.png'),[Drawing.Imaging.ImageFormat]::Png)
}
$atlas.Dispose()
