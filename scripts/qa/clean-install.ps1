# Windows PowerShell. Test a new installation through the real public downloads.
[CmdletBinding()]
param([Parameter(Mandatory=$true)][string]$Folder)
$ErrorActionPreference='Stop'
Add-Type -AssemblyName System.IO.Compression.FileSystem
$setup=(Resolve-Path -LiteralPath "$Folder\GitHub-Release\Setup.exe").Path
$work=(New-Item -ItemType Directory -Path ("build\Internet-"+[Guid]::NewGuid().ToString('N'))).FullName
$target="$work\New Game"
$desktop=(New-Item -ItemType Directory -Path "$work\Desktop").FullName
$p=Start-Process -FilePath $setup -ArgumentList "--offline ""$target""" -PassThru -Wait -WindowStyle Hidden
if ($p.ExitCode -ne 1 -or (Test-Path -LiteralPath $target)) {throw 'Expected online-only setup'}
$p=Start-Process -FilePath $setup -ArgumentList "--online ""$target""" -PassThru -Wait -WindowStyle Hidden
if ($p.ExitCode -ne 0) {throw "Clean installation failed with exit code $($p.ExitCode)"}
$release=Get-Content -LiteralPath "$target\build\updates\base.txt"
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
$shell=New-Object -ComObject WScript.Shell
$other=$shell.CreateShortcut("$desktop\TMNT 2 QHD.lnk")
$other.TargetPath="$work\Other\TMNT2.exe"
$other.Save()
$legacy=$shell.CreateShortcut("$desktop\TMNT 2 QHD (2).lnk")
$legacy.TargetPath="$target\run_tmnt2.bat"
$legacy.Save()
$method.Invoke($null,@($target,$desktop))
$method.Invoke($null,@($target,$desktop))
$link=$shell.CreateShortcut("$desktop\TMNT 2 QHD (2).lnk")
if ($link.TargetPath -ne "$target\TMNT2.exe" -or $link.WorkingDirectory -ne $target -or
    $shell.CreateShortcut("$desktop\TMNT 2 QHD.lnk").TargetPath -ne "$work\Other\TMNT2.exe" -or
    @(Get-ChildItem -LiteralPath $desktop -File).Count -ne 2) {
    throw 'Wrong, replaced or duplicate desktop shortcut'
}
"PASS: Internet setup $($release[0]), clean install, images, verified game executable and desktop shortcuts in $work"
