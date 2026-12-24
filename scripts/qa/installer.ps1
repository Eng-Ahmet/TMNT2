[CmdletBinding()]
param([Parameter(Mandatory=$true)][string]$Folder,[switch]$Network,[string]$Seed)
$ErrorActionPreference='Stop'
Add-Type -AssemblyName System.IO.Compression.FileSystem
$root=(Resolve-Path -LiteralPath $Folder).Path
$scratch=(New-Item -ItemType Directory -Path ("build\installer-test-"+[Guid]::NewGuid().ToString("N"))).FullName
$personal=Join-Path $root 'TMNT2-Setup.exe'
$web=Join-Path $root 'GitHub-Release\Setup.exe'
$patch=Join-Path $root 'GitHub-Release\TMNT2-Update.zip'
function Invoke-SetupCheck([string]$exe,[string]$options,[int]$expected) {
    $p=Start-Process -FilePath $exe -ArgumentList $options -PassThru -Wait -WindowStyle Hidden
    if($p.ExitCode -ne $expected){throw "Installer returned $($p.ExitCode) for $options"}
    "PASS  $options"
}
$offline="$scratch\Offline copy"
$patched="$scratch\New copy"
Invoke-SetupCheck $personal "--offline ""$offline""" 0
Invoke-SetupCheck $personal "--offline ""$offline""" 1
Invoke-SetupCheck $web "--test ""$patched"" ""$offline"" ""$patch""" 0
$verified=@($offline,$patched)
if ($Seed) {
    $zipSource=(Resolve-Path -LiteralPath $Seed).Path
    $fromArchive="$scratch\From ZIP"
    Invoke-SetupCheck $web "--test ""$fromArchive"" ""$zipSource"" ""$patch""" 0
    $verified+=$fromArchive
    Invoke-SetupCheck $web "--test ""$scratch\No data"" ""$patch"" ""$patch""" 1
    Invoke-SetupCheck $web "--test ""$scratch\Absent"" ""$scratch\Missing"" ""$patch""" 1
    $invalid="$scratch\duplicate.zip"
    $duplicate=[IO.Compression.ZipFile]::Open($invalid,'Create')
    try {
        [void]$duplicate.CreateEntry('game/TMNT.DAT')
        [void]$duplicate.CreateEntry('game/TMNT.DAT')
    } finally { $duplicate.Dispose() }
    Invoke-SetupCheck $web "--test ""$scratch\Duplicate"" ""$invalid"" ""$patch""" 1
    foreach($name in 'No data','Absent','Duplicate') {
        if (Test-Path -LiteralPath "$scratch\$name") {throw 'Rejected source published an installation'}
    }
}
if ($Network) {
    Invoke-SetupCheck $personal "--online ""$scratch\Network""" 0
    # Reproduce installation from retail data alone, with no archives folder or ZIP.
    $src=New-Item -ItemType Directory -Path "$scratch\Original\game"
    Copy-Item -Path "$offline\game\*" -Destination $src.FullName
    [IO.File]::WriteAllText("$($src.FullName)\TMNT2.ini",'WIDTH=800')
    [IO.File]::WriteAllText("$($src.FullName)\TMNT2V00.DAT",'video fixture')
    [IO.File]::WriteAllText("$($src.FullName)\tmntsave.dat",'progress')
    $fresh="$scratch\Recovered"
    Invoke-SetupCheck $web "--online ""$fresh"" ""$($src.FullName)""" 0
    $images='archives\runtime-images.zip'
    if ((Test-Path -LiteralPath "$scratch\Original\archives") -or
        !(Test-Path -LiteralPath "$fresh\build\updates\base.txt") -or
        (Test-Path -LiteralPath "$fresh\game\tmntsave.dat") -or
        [IO.File]::ReadAllText("$($src.FullName)\TMNT2.ini") -ne 'WIDTH=800' -or
        [IO.File]::ReadAllText("$($src.FullName)\tmntsave.dat") -ne 'progress' -or
        [IO.File]::ReadAllText("$fresh\game\TMNT2V00.DAT") -ne 'video fixture' -or
        !(Select-String -Quiet -LiteralPath "$fresh\game\TMNT2.ini" -Pattern '^WIDTH=2560$') -or
        (Get-FileHash -LiteralPath "$fresh\$images").Hash -ne (Get-FileHash -LiteralPath "$offline\$images").Hash) {
        throw 'Missing or invalid image download, or modified source folder'
    }
}
$bad=Join-Path $scratch 'invalid.zip'
Copy-Item -LiteralPath $patch -Destination $bad
$a=[IO.Compression.ZipFile]::Open($bad,'Update')
try {
    $e=$a.GetEntry('scripts/lan.ps1')
    $s=$e.Open()
    try {$s.WriteByte(0)} finally {$s.Dispose()}
} finally {$a.Dispose()}
Invoke-SetupCheck $web "--test ""$scratch\Bad"" ""$offline"" ""$bad""" 1
$a=[IO.Compression.ZipFile]::Open($bad,'Update')
try { [void]$a.CreateEntry('../escape.txt') } finally {$a.Dispose()}
Invoke-SetupCheck $web "--test ""$scratch\Unsafe"" ""$offline"" ""$bad""" 1
if ((Test-Path -LiteralPath "$scratch\Bad") -or (Test-Path -LiteralPath "$scratch\Unsafe") -or (Test-Path -LiteralPath "$scratch\escape.txt")) {throw 'Failed installation exposed files.'}
$targets=$verified
if ($Network) { $targets+=@($fresh,"$scratch\Network") }
foreach ($d in $targets) {
    if (!(Test-Path -LiteralPath "$d\TMNT2.exe") -or
        (Get-FileHash -LiteralPath "$d\game\TMNT2_HD.exe").Hash -ne
        (Get-FileHash -LiteralPath "$d\bin\win\d3d9\release\TMNT2.exe").Hash) {
        throw "Missing launcher or mismatched game executable in $d"
    }
}
foreach ($line in (Get-Content -LiteralPath "$root\metadata\files.txt"|Select-Object -Skip 1)) {
    $type,$hash,$name=$line.Split(' ')
    foreach($d in $verified) {
        if ($name -eq 'game/TMNT2.ini' -and $d -ne $offline) {
            if (!(Select-String -Quiet -LiteralPath "$d\$name" -Pattern '^WIDTH=2560$')) {throw 'Expected QHD settings'}
        } elseif ((Get-FileHash -LiteralPath "$d\$name").Hash -ne $hash) {throw "Mismatch $name"}
    }
}
$zip=[IO.Compression.ZipFile]::OpenRead($patch)
try {
    if($zip.Entries.Count -ne 9 -or ($zip.Entries | Where-Object {$_.FullName -match '^(game|archives|assets|data)/|save|\.dat$'})) {throw 'Unexpected public contents'}
} finally {$zip.Dispose()}
"All installed files verified in $scratch"
