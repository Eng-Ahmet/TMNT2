# Windows PowerShell. Build an isolated test installer without any retail bytes.
param([string]$Folder='build/ci-release')
$ErrorActionPreference='Stop'
Add-Type -AssemblyName System.IO.Compression.FileSystem
$work=(New-Item -ItemType Directory -Path ("build\legacy test "+[Guid]::NewGuid().ToString('N'))).FullName
$seed="$work\seed.zip"
$old="$work\Original"
$zip=[IO.Compression.ZipFile]::Open($seed,'Create')
function Write-TestEntry($archive,[string]$name,[string]$text) {
    $stream=$archive.CreateEntry($name).Open()
    try {
        $bytes=[Text.Encoding]::ASCII.GetBytes($text)
        $stream.Write($bytes,0,$bytes.Length)
    } finally { $stream.Dispose() }
}
try {
    foreach ($line in (Get-Content -LiteralPath "$Folder\metadata\files.txt" | Select-Object -Skip 1)) {
        $type,$hash,$name=$line.Split(' ')
        if ($type -eq 'base') {
            if ($name -eq 'game/TMNT2.ini' -or $name -like 'game/TMNT2V*') {continue}
            [void][IO.Directory]::CreateDirectory((Split-Path -Parent "$old\$name"))
            [IO.File]::WriteAllText("$old\$name",$name)
        }
        $text=if ($name -eq 'run_tmnt2.bat') {'@echo ready>launched.txt'} else {$name}
        Write-TestEntry $zip $name $text
    }
    Write-TestEntry $zip 'game/TMNT2.ini' 'old defaults'
    foreach ($i in 0..5) {Write-TestEntry $zip "game/TMNT2V0$i.DAT" ''}
    Write-TestEntry $zip 'Setup.exe' 'test'
} finally { $zip.Dispose() }
$packages="$work\packages"
& "$PSScriptRoot\..\pack-online.ps1" -Seed $seed -Output $packages | Out-Null
$web="$packages\GitHub-Release\Setup.exe"
$update="$packages\GitHub-Release\TMNT2-Update.zip"
function Test-Import([string]$source,[string]$target,[int]$expected) {
    $p=Start-Process -FilePath $web -ArgumentList "--test ""$target"" ""$source"" ""$update""" -PassThru -Wait -WindowStyle Hidden
    if ($p.ExitCode -ne $expected) {throw "Unexpected installer result for $source ($($p.ExitCode))"}
    if ($expected) {
        if (Test-Path -LiteralPath $target) {throw 'Failed import published an installation'}
        return
    }
    if ([IO.File]::ReadAllText("$target\game\TMNT2.ini") -ne "[SCREEN]`r`nWIDTH=2560`r`nHEIGHT=1440`r`nDEPTH=32`r`n" -or
        [IO.File]::ReadAllText("$target\game\TMNT2V00.DAT") -ne 'movie fixture' -or
        [IO.File]::ReadAllText("$target\game\TMNT2V05.DAT") -ne 'last reel' -or
        (Get-Item -LiteralPath "$target\game\TMNT2V01.DAT").Length -ne 0 -or
        [IO.File]::ReadAllText("$target\game\TMNT2_HD.exe") -ne 'bin/win/d3d9/release/TMNT2.exe' -or
        (Test-Path -LiteralPath "$target\game\tmntsave.dat") -or
        (Test-Path -LiteralPath "$target\game\TMNT2.exe")) { throw 'Incorrect legacy import' }
    $p=Start-Process -FilePath "$target\TMNT2.exe" -WorkingDirectory $work -PassThru -Wait -WindowStyle Hidden
    if ($p.ExitCode -or (Get-Content -LiteralPath "$target\launched.txt") -ne 'ready') { throw 'Launcher failed' }
}
[IO.File]::WriteAllText("$old\game\TMNT2.ini",'WIDTH=800')
[IO.File]::WriteAllText("$old\game\TMNT2V00.DAT",'movie fixture')
[IO.File]::WriteAllText("$old\game\TMNT2V05.DAT",'last reel')
[IO.File]::WriteAllText("$old\game\tmntsave.dat",'progress')
[IO.File]::WriteAllText("$old\game\TMNT2.exe",'legacy executable')
Test-Import "$old\game" "$work\From folder" 0
if ([IO.File]::ReadAllText("$old\game\tmntsave.dat") -ne 'progress' -or
    [IO.File]::ReadAllText("$old\game\TMNT2.ini") -ne 'WIDTH=800' -or
    [IO.File]::ReadAllText("$old\game\TMNT2.exe") -ne 'legacy executable' -or
    (Test-Path -LiteralPath "$old\game\TMNT2V01.DAT")) {throw 'Changed the old installation'}
$nested="$work\Original.zip"
$zip=[IO.Compression.ZipFile]::Open($nested,'Create')
try {
    foreach ($file in (Get-ChildItem -LiteralPath $old -File -Recurse)) {
        if ($file.Name -eq 'TMNT2.ini') {continue}
        $key='Backup/'+$file.FullName.Substring($old.Length+1).Replace('\','/').ToLowerInvariant()
        [void][IO.Compression.ZipFileExtensions]::CreateEntryFromFile($zip,$file.FullName,$key)
    }
    Write-TestEntry $zip 'Backup/game/../../escape.txt' 'ignored'
} finally { $zip.Dispose() }
Test-Import $nested "$work\From ZIP" 0
if (Test-Path -LiteralPath "$work\escape.txt") {throw 'Unexpected file outside installation'}
[IO.File]::WriteAllText("$old\game\TMNTE.DAT",'damaged')
Test-Import $old "$work\Damaged" 1
"PASS: old settings, missing config, movies, saves, nested ZIP, launcher and damaged core files."
