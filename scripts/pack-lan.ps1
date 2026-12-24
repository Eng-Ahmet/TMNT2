# Package the built LAN update without retail archives or saves.
param([string]$Output = 'build/TMNT2-LAN-update.zip')
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.IO.Compression.FileSystem
$files = @('run_tmnt2.bat','run_tmnt2_lan.bat','run_tmnt2_online.bat','scripts/lan.ps1','scripts/assets/images.ps1',
    'archives/runtime-images.zip','bin/win/d3d9/release/TMNT2.exe',
    'build/kora-target/release/tmnt-lan.exe','.agent/rules/lan.md')
foreach ($item in $files) {
    if (!(Test-Path -LiteralPath $item -PathType Leaf)) { throw "Missing $item" }
}
$path = [IO.Path]::GetFullPath((Join-Path $PWD $Output))
$zip = [IO.Compression.ZipFile]::Open($path,'Create')
try {
    foreach ($item in $files) {
        [void][IO.Compression.ZipFileExtensions]::CreateEntryFromFile($zip,(Resolve-Path -LiteralPath $item).Path,$item,'Optimal')
    }
    [void]$zip.CreateEntry('game/')
} finally { $zip.Dispose() }
$zip = [IO.Compression.ZipFile]::OpenRead($path)
try {
    foreach ($item in $files) {
        $stream = $zip.GetEntry($item).Open()
        try {
            if ((Get-FileHash -InputStream $stream).Hash -ne (Get-FileHash -LiteralPath $item).Hash) { throw "Mismatch in $item" }
        } finally { $stream.Dispose() }
    }
} finally { $zip.Dispose() }
Write-Output "Verified $path"
