# Build a public code-only update and selected per-user installers. Never publishes files.
[CmdletBinding()]
param([string]$Seed,[string]$SigningThumbprint,[switch]$Preview,
      [string]$Output='build\Installer',[string]$Repository='Eng-Ahmet/TMNT2')
$ErrorActionPreference='Stop'
if ($PWD.Path -ne (Split-Path -Parent $PSScriptRoot)) {throw 'Run at repository root.'}
if ($Repository -notmatch '^[a-zA-Z0-9][a-zA-Z0-9-]*/[a-zA-Z0-9][a-zA-Z0-9._-]*$') {throw 'Invalid GitHub owner/repository'}
if ($Seed -and ($Preview -or $PSBoundParameters.ContainsKey('SigningThumbprint'))) {
    throw 'Build previews and signed public releases from local build outputs, without a private seed.'
}
if ($PSBoundParameters.ContainsKey('SigningThumbprint')) {
    . "$PSScriptRoot\installer\signing.ps1"
    $signTool=Initialize-EditionSigning $SigningThumbprint
} else { $signTool=$null }
if ($Seed) { $inputFile=(Resolve-Path -LiteralPath $Seed).Path }
$dir=(New-Item -ItemType Directory -Path $Output).FullName
$pub=(New-Item -ItemType Directory -Path "$dir\GitHub-Release").FullName
$work=(New-Item -ItemType Directory -Path "$dir\metadata").FullName
Add-Type -AssemblyName System.IO.Compression.FileSystem
$code=@('run_tmnt2.bat','run_tmnt2_lan.bat','run_tmnt2_online.bat','scripts/assets/images.ps1',
         'scripts/lan.ps1','bin/win/d3d9/release/TMNT2.exe','build/kora-target/release/tmnt-lan.exe',
         'build/kora-target/release/tmnt-session.exe','build/kora-target/release/vcruntime140.dll')
$data=@('archives/runtime-images.zip','game/TMNT.DAT','game/TMNTE.DAT','game/SeData.bin',
         'game/TrSeData.bin','game/WaveData.bin')
$meta=@($Repository)
if ($Seed) {
    $data+='game/TMNT2.ini'
    foreach ($i in 0..5) {$data+="game/TMNT2V0$i.DAT"}
    $full=[IO.Compression.ZipFile]::OpenRead($inputFile)
} else {
    # GitHub runners have no retail data. Pin the compatible data release
    # by its hashes and package only the binaries and public launch scripts.
    $base=Get-Content -LiteralPath 'scripts/installer/base.sha256'
    if ($base.Count -ne $data.Count) {throw 'Unexpected base manifest size'}
    for($i=0;$i -lt $data.Count;$i++){
        if($base[$i] -cnotmatch '^base [A-F0-9]{64} ' -or $base[$i].Substring(70) -cne $data[$i]) {
            throw "Check base hash for $($data[$i])"
        }
    }
    $meta+=$base
    $runtime=Get-ChildItem "$env:ProgramFiles\Microsoft Visual Studio\*\*\VC\Redist\MSVC\*\x64\Microsoft.VC*.CRT\vcruntime140.dll" |
        Sort-Object -Descending -Property FullName | Select-Object -First 1 -ExpandProperty FullName
    if (!$runtime) {throw 'Missing the Visual C++ x64 redistributable'}
}
$package="$pub\TMNT2-Update.zip"
try {
    if ($Seed) {
        foreach ($optional in 'strbgm.vas','voice0.bin','voice1.bin','voice2.bin','voice3.bin') {
            if ($full.GetEntry("game/$optional")) {$data+="game/$optional"}
        }
        if ($full.Entries.Count -ne ($code.Count+$data.Count+1) -or !$full.GetEntry('Setup.exe')) {throw 'Unknown private layout'}
    }
    $update=[IO.Compression.ZipFile]::Open($package,'Create')
    try {
        if (!$Seed) {
            foreach ($name in $code) {
                $path=if ($name.EndsWith('.dll')) {$runtime} else {(Resolve-Path -LiteralPath $name).Path}
                if (!(Get-Item -LiteralPath $path).Length) {throw "Empty file $name"}
                if ($signTool -and $name -match '\.(exe|ps1)$') {
                    $copy=Join-Path $work "signed\$name"
                    [void][IO.Directory]::CreateDirectory((Split-Path -Parent $copy))
                    [IO.File]::Copy($path,$copy)
                    Set-EditionSignature $copy $signTool $SigningThumbprint
                    $path=$copy
                }
                if ($signTool -and $name.EndsWith('.dll')) {
                    $sig=Get-AuthenticodeSignature -LiteralPath $path
                    if ($sig.Status -ne 'Valid' -or $sig.SignerCertificate.Subject -notmatch 'O=Microsoft Corporation') {
                        throw 'Expected an authentic Microsoft Visual C++ runtime.'
                    }
                }
                $meta+="code $((Get-FileHash -LiteralPath $path).Hash) $name"
                [void][IO.Compression.ZipFileExtensions]::CreateEntryFromFile($update,$path,$name,'Optimal')
            }
        } else {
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
        }
    } finally {$update.Dispose()}
} finally {if ($Seed) {$full.Dispose()}}
[IO.File]::WriteAllLines("$work\files.txt",[string[]]$meta,[Text.Encoding]::ASCII)
$launcher=Join-Path $work 'Launcher.exe'
& "$PSScriptRoot\installer\build-launcher.ps1" -Output $launcher
if ($signTool) { Set-EditionSignature $launcher $signTool $SigningThumbprint }
$compiler=Join-Path $env:WINDIR 'Microsoft.NET\Framework64\v4.0.30319\csc.exe'
# Give the downloadable installer a Windows file version matching the tag.
# The launcher continues to choose updates from the stable release feed.
$versionSource=$null
if (!$Preview -and !$Seed -and $env:GITHUB_REF -cmatch '^refs/tags/v([0-9]+\.[0-9]+\.[0-9]+)$') {
    $fileVersion=$Matches[1]+'.0'
    $versionSource=Join-Path $work 'SetupVersion.cs'
    [IO.File]::WriteAllText($versionSource,('[assembly: System.Reflection.AssemblyFileVersion("'+$fileVersion+'")]'))
}
$installers=@("$pub\Setup.exe")
if ($Seed) {$installers+="$dir\TMNT2-Setup.exe"}
foreach ($file in $installers) {
    $extra=@()
    if ($versionSource) { $extra+=$versionSource }
    if ($Preview) { $extra+="/resource:$package,Preview" }
    if ($file -eq "$dir\TMNT2-Setup.exe") {$extra+="/resource:$inputFile,Seed"}
    & $compiler /nologo /target:winexe /platform:x64 /optimize+ /codepage:65001 "/out:$file" "/resource:$work\files.txt,Files" @extra "/resource:$launcher,Launcher" /win32manifest:scripts\installer\Setup.manifest /win32icon:scripts\installer\Setup.ico /resource:scripts\installer\Cover.jpg,Cover /reference:System.Windows.Forms.dll /reference:System.Drawing.dll /reference:System.IO.Compression.dll /reference:System.IO.Compression.FileSystem.dll /reference:Microsoft.CSharp.dll /reference:System.Web.Extensions.dll scripts\installer\OnlineSetup.cs scripts\installer\Upgrade.cs scripts\installer\EditionBrand.cs scripts\installer\SetupImages.cs scripts\installer\SetupFiles.cs scripts\installer\SetupShortcut.cs
    if ($LASTEXITCODE) {throw 'Installer compilation failed.'}
    if ($versionSource -and (Get-Item -LiteralPath $file).VersionInfo.FileVersion -ne $fileVersion) {
        throw 'Installer version does not match the release tag.'
    }
    if ($signTool) { Set-EditionSignature $file $signTool $SigningThumbprint }
}
$hashes=Get-FileHash -LiteralPath ($installers+@($package))
$hashes | Format-List Path,Hash
$publicHashes=$hashes | Where-Object { (Split-Path -Parent $_.Path) -eq $pub } |
    ForEach-Object { $_.Hash+'  '+(Split-Path -Leaf $_.Path) }
[IO.File]::WriteAllText("$pub\SHA256SUMS.txt",($publicHashes -join "`n")+"`n",[Text.Encoding]::ASCII)
