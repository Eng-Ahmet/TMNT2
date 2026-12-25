# Windows PowerShell. Test a new installation through the real public downloads.
[CmdletBinding()]
param([Parameter(Mandatory=$true)][string]$Folder,[switch]$Preview)
$ErrorActionPreference='Stop'
Add-Type -AssemblyName System.IO.Compression.FileSystem
$setup=(Resolve-Path -LiteralPath "$Folder\GitHub-Release\Setup.exe").Path
$work=(New-Item -ItemType Directory -Path ("build\Internet-"+[Guid]::NewGuid().ToString('N'))).FullName
# Keep this script ASCII-readable by Windows PowerShell 5.1. Mix scripts that
# can't all be represented by a legacy Windows code page in one install.
$target="$work\New Game " + (-join [char[]](0x623,0x644,0x639,0x627,0x628,32,0x6771,0x4eac,32,0x416,32,0xf1))
$desktop=(New-Item -ItemType Directory -Path "$work\Desktop").FullName
$p=Start-Process -FilePath $setup -ArgumentList "--offline ""$target""" -PassThru -Wait -WindowStyle Hidden
if ($p.ExitCode -ne 1 -or (Test-Path -LiteralPath $target)) {throw 'Expected online-only setup'}
$p=Start-Process -FilePath $setup -ArgumentList "--online ""$target""" -PassThru -Wait -WindowStyle Hidden
if ($p.ExitCode -ne 0) {throw "Clean installation failed with exit code $($p.ExitCode)"}
$stamp=if ($Preview) {'preview.txt'} else {'base.txt'}
$release=Get-Content -LiteralPath "$target\build\updates\$stamp"
if ($Preview) {
    if (Test-Path -LiteralPath "$target\build\updates\base.txt") {throw 'Preview must not claim a stable release'}
    foreach ($line in (Get-Content -LiteralPath "$Folder\metadata\files.txt")) {
        if (!$line.StartsWith('code ')) {continue}
        $type,$hash,$name=$line.Split(' ')
        if ((Get-FileHash -LiteralPath "$target\$name").Hash -ne $hash) {throw "Preview mismatch $name"}
    }
}
if ($release[0] -notmatch '^v\d+\.\d+\.\d+$' -or $release[1] -notmatch '^[0-9a-f]{64}$') {throw 'Missing release information'}
foreach ($line in (Get-Content -LiteralPath 'scripts/installer/base.sha256')) {
    $type,$hash,$name=$line.Split(' ')
    if ((Get-FileHash -LiteralPath "$target\$name").Hash -ne $hash) {throw "Base file mismatch: $name"}
}
if ((Test-Path -LiteralPath "$target\game\tmntsave.dat") -or (Test-Path -LiteralPath "$target\payload.tmp") -or
    !(Test-Path -LiteralPath "$target\TMNT2.exe") -or
    (Get-FileHash -LiteralPath "$target\game\TMNT2_HD.exe").Hash -ne (Get-FileHash -LiteralPath "$target\bin\win\d3d9\release\TMNT2.exe").Hash) {
    throw 'Unexpected installation contents'
}
$images=[IO.Compression.ZipFile]::OpenRead("$target\archives\runtime-images.zip")
try {
    foreach ($entry in $images.Entries) {
        $stream=$entry.Open()
        try {
            if ((Get-FileHash -InputStream $stream).Hash -ne (Get-FileHash -LiteralPath "$target\$($entry.FullName)").Hash) {
                throw "Image mismatch: $($entry.FullName)"
            }
        } finally { $stream.Dispose() }
    }
    "Verified $($images.Entries.Count) extracted images."
} finally { $images.Dispose() }
# Call the same shortcut creation method as the form without modifying the real Desktop.
$type=[Reflection.Assembly]::LoadFile($setup).GetType('OnlineSetup')
$method=$type.GetMethod('CreateShortcut',[Reflection.BindingFlags]'Static,NonPublic')
$shortcut=$type.Assembly.GetType('SetupShortcut')
$read=$shortcut.GetMethod('Read',[Reflection.BindingFlags]'Static,NonPublic')
$write=$shortcut.GetMethod('Write',[Reflection.BindingFlags]'Static,NonPublic')
$label=if ($Preview) {'TMNT 2 Preview'} else {'TMNT 2 QHD'}
$write.Invoke($null,@("$desktop\$label.lnk","$work\Other\TMNT2.exe"))
$write.Invoke($null,@("$desktop\$label (2).lnk","$target\run_tmnt2.bat"))
$method.Invoke($null,@($target,$desktop))
$method.Invoke($null,@($target,$desktop))
$link=$read.Invoke($null,@("$desktop\$label (2).lnk"))
if ($link[0] -ne "$target\TMNT2.exe" -or $link[1] -ne $target -or
    $read.Invoke($null,@("$desktop\$label.lnk"))[0] -ne "$work\Other\TMNT2.exe" -or
    @(Get-ChildItem -LiteralPath $desktop -File).Count -ne 2) {
    throw 'Wrong, replaced or duplicate desktop shortcut'
}
"PASS: Internet setup (preview=$Preview, stable=$($release[0])), clean install, images, verified game executable and desktop shortcuts in $work"
