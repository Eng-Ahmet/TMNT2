# Windows PowerShell 5.1. Exercise the real validation and activation path
# with local transport fixtures. Never download or execute the test binaries.
param([string]$Folder='build/ci-release')
$ErrorActionPreference='Stop'
Add-Type -AssemblyName System.IO.Compression.FileSystem
$package=(Resolve-Path -LiteralPath "$Folder/GitHub-Release/TMNT2-Update.zip").Path
$public=Split-Path -Parent $package
$metadata=Get-Content -LiteralPath "$Folder/metadata/files.txt"
$lines=Get-Content -LiteralPath "$public/SHA256SUMS.txt"
if ($lines.Count -ne 2 -or @(Get-ChildItem -LiteralPath $public -File).Count -ne 3) {throw 'Expected only the public release assets'}
foreach ($file in 'Setup.exe','TMNT2-Update.zip') {
    $expected=(Get-FileHash -LiteralPath "$public/$file").Hash+"  $file"
    if ($lines -notcontains $expected) {throw "Invalid checksum $file"}
}
. "$PSScriptRoot\..\lan.ps1" -LibraryOnly
$root=(New-Item -ItemType Directory -Path ("build\Update Test "+[guid]::NewGuid().ToString('N'))).FullName
$store=Join-Path $root 'build\updates'
$current=Join-Path $store 'current'
$game=New-Item -ItemType Directory -Path "$root\game"
[IO.File]::WriteAllText("$game\tmntsave.dat",'existing progress')
$script:requests=0
$script:downloads=0
$script:offline=$false
$script:failRead=$false
$script:zipPath=$package
$script:hash=(Get-FileHash -LiteralPath $package).Hash
$script:version='v1.0.0'
function Read-ReleaseInfo {
    $script:requests++
    if ($script:offline) {throw 'Fixture offline'}
    $asset=@{
        name='TMNT2-Update.zip'
        browser_download_url="https://github.com/$repository/releases/download/$script:version/TMNT2-Update.zip"
        digest="sha256:$script:hash"
        size=(Get-Item -LiteralPath $script:zipPath).Length
    }
    return @{tag_name=$script:version;assets=@($asset)}
}
function Save-ReleaseAsset([uri]$Uri,[string]$Path,[long]$Length) {
    $script:downloads++
    if ($script:failRead) {throw 'Fixture timeout'}
    $source=[IO.File]::OpenRead($script:zipPath)
    try {
        $out=[IO.File]::OpenWrite($Path)
        try { Copy-BoundedStream $source $out $Length } finally {$out.Dispose()}
    } finally { $source.Dispose() }
}
function Assert-ActiveVersion([string]$Version) {
    if (!(Invoke-GameUpdate)) {throw 'No release selected'}
    $state=Read-InstalledRelease $current
    if ("v$($state.Version)" -ne $Version) {throw "Expected $Version"}
    foreach ($line in $metadata) {
        if (!$line.StartsWith('code ')) {continue}
        $kind,$sha,$name=$line.Split(' ')
        if ((Get-FileHash -LiteralPath "$current\$name").Hash -ne $sha) {throw "Wrong bytes for $name"}
    }
    if ([IO.File]::ReadAllText("$game\tmntsave.dat") -ne 'existing progress') {throw 'Save modified'}
}
$script:offline=$true
if (Invoke-GameUpdate) {throw 'Expected offline base installation'}
$script:offline=$false
Assert-ActiveVersion 'v1.0.0'
& {
    # A launcher started from cmd.exe may not have PowerShell's hash helper.
    function Get-FileHash {throw 'Get-FileHash unavailable'}
    if (!(Invoke-GameUpdate)) {throw 'Cannot select the installed release from a minimal shell'}
}
if ($script:downloads -ne 1 -or $script:requests -ne 3) {throw 'Unnecessary download or missing startup check'}
$script:version='v1.1.0'
$script:hash='0'*64
Assert-ActiveVersion 'v1.0.0'
$script:hash=(Get-FileHash -LiteralPath $package).Hash
$script:failRead=$true
Assert-ActiveVersion 'v1.0.0'
$script:failRead=$false
foreach ($case in 'outside','missing','duplicate') {
    $script:zipPath="$root\$case.zip"
    [IO.File]::Copy($package,$script:zipPath)
    $archive=[IO.Compression.ZipFile]::Open($script:zipPath,'Update')
    try {
        switch ($case) {
            'outside' { [void]$archive.CreateEntry('../escape.txt') }
            'missing' { $archive.GetEntry('scripts/lan.ps1').Delete() }
            'duplicate' { [void]$archive.CreateEntry('scripts/lan.ps1') }
        }
    } finally {$archive.Dispose()}
    $script:hash=(Get-FileHash -LiteralPath $script:zipPath).Hash
    Assert-ActiveVersion 'v1.0.0'
}
if (Test-Path -LiteralPath "$store\escape.txt") {throw 'Untrusted path extracted'}
$script:zipPath=$package
$script:hash=(Get-FileHash -LiteralPath $package).Hash
Assert-ActiveVersion 'v1.1.0'
$script:version='v1.0.0'
Assert-ActiveVersion 'v1.1.0'
$script:offline=$true
Assert-ActiveVersion 'v1.1.0'
[IO.File]::WriteAllText("$current\scripts\lan.ps1",'broken')
Assert-ActiveVersion 'v1.0.0'
# A newer in-place installation must outrank the cached startup update.
[IO.File]::WriteAllLines("$store\base.txt",@('v1.2.0',$script:hash))
if (Invoke-GameUpdate) {throw 'Older cache selected offline after setup'}
$script:offline=$false
$script:version='v1.2.0'
$before=$script:downloads
if ((Invoke-GameUpdate) -or $script:downloads -ne $before) {throw 'Reinstalled existing base'}
$script:version='v1.3.0'
Assert-ActiveVersion 'v1.3.0'
$script:offline=$true
Assert-ActiveVersion 'v1.3.0'
"PASS: startup, no-op, bad hash, timeout, ZIP validation, upgrade, downgrade, offline, recovery, newer base, save. $script:requests requests."
