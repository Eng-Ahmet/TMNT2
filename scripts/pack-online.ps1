# Build a public code-only update and two per-user installers. Never publishes files.
[CmdletBinding()]
param([Parameter(Mandatory=$true)][string]$Seed,
      [string]$Output='build\Installer',[string]$Repository='Eng-Ahmet/TMNT2')
$ErrorActionPreference='Stop'
if ($PWD.Path -ne (Split-Path -Parent $PSScriptRoot)) {throw 'Run at repository root.'}
if ($Repository -notmatch '^[a-zA-Z0-9][a-zA-Z0-9-]*/[a-zA-Z0-9][a-zA-Z0-9._-]*$') {throw 'Invalid GitHub owner/repository'}
$inputFile=(Resolve-Path -LiteralPath $Seed).Path
$dir=(New-Item -ItemType Directory -Path $Output).FullName
$pub=(New-Item -ItemType Directory -Path "$dir\GitHub-Release").FullName
$work=(New-Item -ItemType Directory -Path "$dir\metadata").FullName
Add-Type -AssemblyName System.IO.Compression.FileSystem
$code=@('run_tmnt2.bat','run_tmnt2_lan.bat','run_tmnt2_online.bat','scripts/assets/images.ps1',
         'scripts/lan.ps1','bin/win/d3d9/release/TMNT2.exe','build/kora-target/release/tmnt-lan.exe',
         'build/kora-target/release/tmnt-session.exe','build/kora-target/release/vcruntime140.dll')
$data=@('archives/runtime-images.zip','game/TMNT.DAT','game/TMNTE.DAT','game/SeData.bin',
         'game/TrSeData.bin','game/WaveData.bin','game/TMNT2.ini')
foreach ($i in 0..5) {$data+="game/TMNT2V0$i.DAT"}
$full=[IO.Compression.ZipFile]::OpenRead($inputFile)
$package="$pub\TMNT2-Update.zip"
try {
    foreach ($optional in 'strbgm.vas','voice0.bin','voice1.bin','voice2.bin','voice3.bin') {
        if ($full.GetEntry("game/$optional")) {$data+="game/$optional"}
    }
    if ($full.Entries.Count -ne ($code.Count+$data.Count+1) -or !$full.GetEntry('Setup.exe')) {throw 'Unknown private layout'}
    $meta=@($Repository)
    $update=[IO.Compression.ZipFile]::Open($package,'Create')
    try {
        foreach ($name in ($code+$data)) {
            $entry=$full.GetEntry($name)
            if (!$entry) {throw "Missing $name"}
            $stream=$entry.Open()
            try { $hash=(Get-FileHash -Algorithm SHA256 -InputStream $stream).Hash } finally { $stream.Dispose() }
            $type=if ($code -contains $name) {'code'} else {'base'}
            $meta+="$type $hash $name"
            if ($type -eq 'base') {continue}
            $s=$entry.Open()
            $o=$update.CreateEntry($name).Open()
            try {$s.CopyTo($o)} finally {$s.Dispose();$o.Dispose()}
        }
    } finally {$update.Dispose()}
} finally {$full.Dispose()}
[IO.File]::WriteAllLines("$work\files.txt",[string[]]$meta,[Text.Encoding]::ASCII)
$compiler=Join-Path $env:WINDIR 'Microsoft.NET\Framework64\v4.0.30319\csc.exe'
foreach ($file in "$pub\Setup-Online.exe","$dir\TMNT2-Setup.exe") {
    $extra=@()
    if ($file -eq "$dir\TMNT2-Setup.exe") {$extra+="/resource:$inputFile,Seed"}
    & $compiler /nologo /target:winexe /platform:x64 /optimize+ /codepage:65001 "/out:$file" "/resource:$work\files.txt,Files" @extra /win32manifest:scripts\installer\Setup.manifest /reference:System.Windows.Forms.dll /reference:System.Drawing.dll /reference:System.IO.Compression.dll /reference:System.IO.Compression.FileSystem.dll /reference:System.Web.Extensions.dll scripts\installer\OnlineSetup.cs
    if ($LASTEXITCODE) {throw 'Installer compilation failed.'}
}
Get-FileHash -LiteralPath "$dir\TMNT2-Setup.exe","$pub\Setup-Online.exe",$package | Format-List Path,Hash
