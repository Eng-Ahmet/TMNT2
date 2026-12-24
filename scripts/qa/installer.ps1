[CmdletBinding()]
param([Parameter(Mandatory=$true)][string]$Folder,[switch]$Network)
$ErrorActionPreference='Stop'
Add-Type -AssemblyName System.IO.Compression.FileSystem
$root=(Resolve-Path -LiteralPath $Folder).Path
$scratch=(New-Item -ItemType Directory -Path ("build\installer-test-"+[Guid]::NewGuid().ToString("N"))).FullName
$personal=Join-Path $root 'TMNT2-Setup.exe'
$web=Join-Path $root 'GitHub-Release\Setup-Online.exe'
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
if($Network){Invoke-SetupCheck $personal "--online ""$scratch\Network""" 0}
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
foreach ($line in (Get-Content -LiteralPath "$root\metadata\files.txt"|Select-Object -Skip 1)) {
    $type,$hash,$name=$line.Split(' ')
    foreach($d in $offline,$patched) {
        if ((Get-FileHash -LiteralPath "$d\$name").Hash -ne $hash) {throw "Mismatch $name"}
    }
}
$zip=[IO.Compression.ZipFile]::OpenRead($patch)
try {
    if($zip.Entries.Count -ne 9 -or ($zip.Entries | Where-Object {$_.FullName -match '^(game|archives|assets|data)/|save|\.dat$'})) {throw 'Unexpected public contents'}
} finally {$zip.Dispose()}
"All installed files verified in $scratch"
