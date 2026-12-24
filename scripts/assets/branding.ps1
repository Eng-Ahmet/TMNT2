# Export the transparent artwork to Windows icons and the title's embedded RGBA raster.
$ErrorActionPreference='Stop'
Add-Type -AssemblyName System.Drawing
function Export-EditionIcon([string]$Source,[string]$Output,[string]$Raster) {
    $src=[Drawing.Bitmap]::new((Resolve-Path -LiteralPath $Source).Path)
    $sizes=16,24,32,48,64,128,256
    $frames=@()
    try {
        foreach ($size in $sizes) {
            $bmp=[Drawing.Bitmap]::new($size,$size)
            $canvas=[Drawing.Graphics]::FromImage($bmp)
            $stream=[IO.MemoryStream]::new()
            try {
                $canvas.InterpolationMode='HighQualityBicubic'
                $canvas.PixelOffsetMode='HighQuality'
                $canvas.DrawImage($src,0,0,$size,$size)
                $bmp.Save($stream,[Drawing.Imaging.ImageFormat]::Png)
                $frames+=,($stream.ToArray())
                if ($size -eq 128 -and $Raster) {
                    $pixels=[IO.MemoryStream]::new()
                    try {
                        for ($y=0;$y -lt $size;++$y) {
                            for ($x=0;$x -lt $size;++$x) {
                                $p=$bmp.GetPixel($x,$y)
                                $pixels.WriteByte($p.R); $pixels.WriteByte($p.G)
                                $pixels.WriteByte($p.B); $pixels.WriteByte($p.A)
                            }
                        }
                        [IO.File]::WriteAllBytes((Join-Path $PWD $Raster),$pixels.ToArray())
                    } finally { $pixels.Dispose() }
                }
            } finally { $stream.Dispose(); $canvas.Dispose(); $bmp.Dispose() }
        }
    } finally { $src.Dispose() }
    $writer=[IO.BinaryWriter]::new([IO.File]::Create((Join-Path $PWD $Output)))
    try {
        $writer.Write([int16]0); $writer.Write([int16]1); $writer.Write([int16]$sizes.Count)
        $offset=6+16*$sizes.Count
        for ($i=0;$i -lt $sizes.Count;++$i) {
            $dimension=[byte]($sizes[$i]%256)
            $writer.Write($dimension); $writer.Write($dimension)
            $writer.Write([int16]0); $writer.Write([int16]1); $writer.Write([int16]32)
            $writer.Write([int]$frames[$i].Length); $writer.Write([int]$offset)
            $offset+=$frames[$i].Length
        }
        foreach ($bytes in $frames) { $writer.Write([byte[]]$bytes) }
    } finally { $writer.Dispose() }
}
Export-EditionIcon docs/branding/shell.png src/System/PC/expanded.ico src/System/PC/edition.rgba
Export-EditionIcon docs/branding/setup.png scripts/installer/Setup.ico
# Keep the setup download small. The full-resolution poster stays in the repository.
$art=[Drawing.Bitmap]::new((Resolve-Path 'docs/branding/cover.png').Path)
$small=[Drawing.Bitmap]::new($art,480,960)
try { $small.Save((Join-Path $PWD 'scripts/installer/Cover.jpg'),[Drawing.Imaging.ImageFormat]::Jpeg) }
finally { $small.Dispose(); $art.Dispose() }
