# Personal portable build. Only ship the files used by the local PC version.
[CmdletBinding()]
param([string]$Output='build\TMNT2-Full-QHD.zip',[string]$RuntimeDll)
$ErrorActionPreference='Stop'
$root=Split-Path -Parent $PSScriptRoot
if ($PWD.Path -ne $root) { throw 'Run this script from the project root.' }
$outPath=[IO.Path]::GetFullPath((Join-Path $root $Output))
if (Test-Path -LiteralPath $outPath) { throw "Choose a new -Output. Already exists: $outPath" }
Add-Type -AssemblyName System.IO.Compression.FileSystem
$files=[ordered]@{}
foreach ($part in 'run_tmnt2.bat','run_tmnt2_lan.bat','run_tmnt2_online.bat','scripts/assets/images.ps1',
         'scripts/lan.ps1','archives/runtime-images.zip','bin/win/d3d9/release/TMNT2.exe',
         'build/kora-target/release/tmnt-lan.exe','build/kora-target/release/tmnt-session.exe',
         'game/TMNT.DAT','game/TMNTE.DAT','game/SeData.bin','game/TrSeData.bin','game/WaveData.bin',
         'game/TMNT2.ini') { $files[$part]=$part }
foreach ($i in 0..5) { $files["game/TMNT2V0$i.DAT"]="game/TMNT2V0$i.DAT" }
foreach ($name in 'strbgm.vas','voice0.bin','voice1.bin','voice2.bin','voice3.bin') {
    if (Test-Path -LiteralPath "game/$name") { $files["game/$name"]="game/$name" }
}
# Both 64-bit Rust programs load the app-local VC runtime. The x86 game links statically.
if (!$RuntimeDll) {
    $RuntimeDll=Get-ChildItem "$env:ProgramFiles\Microsoft Visual Studio\*\*\VC\Redist\MSVC\*\x64\Microsoft.VC*.CRT\vcruntime140.dll" |
        Sort-Object -Descending -Property FullName | Select-Object -First 1 -ExpandProperty FullName
}
if (!$RuntimeDll) { throw 'Pass -RuntimeDll with the x64 Visual C++ redistributable DLL.' }
$files['build/kora-target/release/vcruntime140.dll']=$RuntimeDll
foreach ($key in $files.Keys) {
    $item=Get-Item -LiteralPath $files[$key] -ErrorAction Stop
    if (!$item.Length -and $key -notmatch '^game/TMNT2V0[0-5]\.DAT$') { throw "Empty file $key" }
}
$images=[IO.Compression.ZipFile]::OpenRead((Resolve-Path 'archives/runtime-images.zip').Path)
try {
    $known=@{}
    foreach ($entry in $images.Entries) {
        $known[$entry.FullName]=$true
        $stream=$entry.Open()
        try {
            if ((Get-FileHash -InputStream $stream).Hash -ne (Get-FileHash -LiteralPath $entry.FullName).Hash) {
                throw "Rebuild runtime-images.zip. Old asset: $($entry.FullName)"
            }
        } finally { $stream.Dispose() }
    }
    foreach ($item in (Get-ChildItem -LiteralPath assets,data/portraits -File -Recurse)) {
        $relative=$item.FullName.Substring($root.Length+1).Replace('\','/')
        if (!$known[$relative]) { throw "Image bundle is missing $relative" }
    }
} finally { $images.Dispose() }

$work=New-Item -ItemType Directory -Path ("build\setup-"+[guid]::NewGuid().ToString('N'))
$manifest=Join-Path $work.FullName 'payload.sha256'
$setup=Join-Path $work.FullName 'Setup.exe'
$lines=foreach ($key in $files.Keys) {
    $hash=(Get-FileHash -Algorithm SHA256 -LiteralPath $files[$key]).Hash
    if ($hash.Length -ne 64) { throw "Missing hash $key" }
    "$hash  $key"
}
[IO.File]::WriteAllLines($manifest,[string[]]$lines,[Text.Encoding]::ASCII)
$launcher=Join-Path $work.FullName 'Launcher.exe'
& "$PSScriptRoot\installer\build-launcher.ps1" -Output $launcher
$compiler=Join-Path $env:WINDIR 'Microsoft.NET\Framework64\v4.0.30319\csc.exe'
& $compiler /nologo /target:winexe /platform:x64 /optimize+ /codepage:65001 "/out:$setup" "/resource:$manifest,Payload" "/resource:$launcher,Launcher" /win32manifest:scripts\installer\Setup.manifest /win32icon:scripts\installer\Setup.ico /resource:scripts\installer\Cover.jpg,Cover /reference:System.Windows.Forms.dll /reference:System.Drawing.dll /reference:Microsoft.CSharp.dll scripts\installer\GameSetup.cs scripts\installer\EditionBrand.cs scripts\installer\SetupImages.cs scripts\installer\SetupFiles.cs scripts\installer\SetupShortcut.cs
if ($LASTEXITCODE) {throw 'Setup build failed.'}
$files['Setup.exe']=$setup
$temp=Join-Path $work.FullName 'package.tmp'
$zip=[IO.Compression.ZipFile]::Open($temp,'Create')
try {
    foreach ($key in $files.Keys) {
        $level=if ($key.EndsWith('.zip')) {'NoCompression'} else {'Optimal'}
        [void][IO.Compression.ZipFileExtensions]::CreateEntryFromFile($zip,(Resolve-Path -LiteralPath $files[$key]).Path,$key,$level)
    }
} finally { $zip.Dispose() }
$zip=[IO.Compression.ZipFile]::OpenRead($temp)
try {
    if ($zip.Entries.Count -ne $files.Count) {throw 'Unexpected entry count'}
    foreach ($key in $files.Keys) {
        $stream=$zip.GetEntry($key).Open()
        try {
            if ((Get-FileHash -InputStream $stream).Hash -ne (Get-FileHash -LiteralPath $files[$key]).Hash) {throw "Mismatch: $key"}
        } finally { $stream.Dispose() }
    }
} finally { $zip.Dispose() }
[IO.File]::Move($temp,$outPath)
Write-Output "Verified $($files.Count) files. $outPath"
Get-FileHash -LiteralPath $outPath | Format-List
