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
$installed="$work\From folder " + (-join [char[]](0x644,0x639,0x628,0x629,32,0x6771,0x4eac)) + [char]::ConvertFromUtf32(0x1F3AE)
Test-Import "$old\game" $installed 0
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
# Re-run public setup in the same folder. No network or personal data needed.
function Test-Upgrade([string]$target,[int]$expected) {
    $p=Start-Process -FilePath $web -ArgumentList "--test ""$target"" ""$old"" ""$update""" -RedirectStandardError "$work\upgrade.log" -PassThru -Wait -WindowStyle Hidden
    if ($p.ExitCode -ne $expected) {throw "Unexpected upgrade result for $target ($($p.ExitCode)) $(Get-Content -LiteralPath "$work\upgrade.log")"}
    if (Get-ChildItem -LiteralPath $work -Directory -Filter '*.part-*') {throw 'Staging directory leaked'}
}
$keep=@{
    'game\tmntsave.dat'='local progress'
    'game\coop\shared.sav'='team progress'
    'game\TMNT2.ini'='custom settings'
    'game\TMNT2_HD.ini'='controller settings'
    'game\TMNT2_original.exe'='original'
    'game\TMNT2V00.DAT'='keep this movie'
    'game\voice0.bin'='optional'
    'game\logs\session.txt'='my log'
    'notes.txt'='local notes'
}
foreach ($key in $keep.Keys) {
    [void][IO.Directory]::CreateDirectory((Split-Path -Parent "$installed\$key"))
    [IO.File]::WriteAllText("$installed\$key",$keep[$key])
}
[void][IO.Directory]::CreateDirectory("$installed\build\updates")
[IO.File]::WriteAllText("$installed\run_tmnt2.bat",'previous launcher')
[IO.File]::WriteAllText("$installed\scripts\lan.ps1",'previous updater')
[IO.File]::WriteAllText("$installed\game\TMNT2_HD.exe",'previous game')
Test-Upgrade $old 1
foreach ($path in 'build\updates\check.lock','game\TMNT2_HD.exe','scripts\lan.ps1') {
    # Allow verification but deny the final move on the updater to exercise rollback.
    $share=if ($path -eq 'scripts\lan.ps1') {'ReadWrite'} else {'None'}
    $handle=[IO.File]::Open("$installed\$path",'OpenOrCreate','ReadWrite',$share)
    try { Test-Upgrade $installed 1 } finally { $handle.Dispose() }
    if ([IO.File]::ReadAllText("$installed\run_tmnt2.bat") -ne 'previous launcher' -or
        [IO.File]::ReadAllText("$installed\scripts\lan.ps1") -ne 'previous updater' -or
        [IO.File]::ReadAllText("$installed\game\TMNT2_HD.exe") -ne 'previous game') {throw 'Failed upgrade changed installed files'}
}
[IO.File]::Move("$installed\game\TMNTE.DAT","$work\saved-data")
Test-Upgrade $installed 0
$backups=@(Get-ChildItem -LiteralPath "$installed\build\updates" -Directory -Filter 'backup-*' |
    Where-Object {Test-Path -LiteralPath "$($_.FullName)\run_tmnt2.bat"})
if ($backups.Count -ne 1 -or [IO.File]::ReadAllText("$($backups[0].FullName)\run_tmnt2.bat") -ne 'previous launcher') {
    throw 'Missing backup of changed files'
}
Test-Upgrade $installed 0
if ([IO.File]::ReadAllText("$installed\game\TMNTE.DAT") -ne 'game/TMNTE.DAT' -or
    [IO.File]::ReadAllText("$installed\game\TMNT2_HD.exe") -ne 'bin/win/d3d9/release/TMNT2.exe' -or
    [IO.File]::ReadAllText("$installed\run_tmnt2.bat") -ne '@echo ready>launched.txt' -or
    [IO.File]::ReadAllText("$installed\scripts\lan.ps1") -ne 'scripts/lan.ps1') {throw 'Incomplete upgrade'}
[IO.File]::WriteAllText("$installed\game\TMNTE.DAT",'unsupported')
Test-Upgrade $installed 1
if ([IO.File]::ReadAllText("$installed\game\TMNTE.DAT") -ne 'unsupported') {throw 'Changed unsupported data'}
foreach ($key in $keep.Keys) {
    if ([IO.File]::ReadAllText("$installed\$key") -ne $keep[$key]) {throw "Replaced user file $key"}
}
"PASS: reinstallation, locks, rollback, backup, missing data, preserved saves, settings and other files."
[IO.File]::WriteAllText("$old\game\TMNTE.DAT",'damaged')
Test-Import $old "$work\Damaged" 1
"PASS: old settings, missing config, movies, saves, nested ZIP, launcher and damaged core files."
