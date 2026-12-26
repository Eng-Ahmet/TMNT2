# Windows PowerShell 5.1 or later. Never overwrite local art.
param([ValidateSet('Ensure','Pack','Previews')] [string]$Mode = 'Ensure',
      [string]$Prefix = '')
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.IO.Compression.FileSystem
$root = (Resolve-Path -LiteralPath "$PSScriptRoot\..\..").Path + '\'
if ($Mode -eq 'Ensure' -and $env:TMNT2_INSTALL_ROOT) {
    $root = (Resolve-Path -LiteralPath $env:TMNT2_INSTALL_ROOT).Path.TrimEnd('\') + '\'
}
$bundle = $root + 'archives\runtime-images.zip'
$pattern = '^(assets/(hd|portraits|materials|training)/([\w-]+/)*[\w-]+\.png(\.rgba)?|assets/hd/manifest\.json|data/portraits/[\w-]+\.jpg)$'

function Read-EntryHash($entry) {
    $stream = $entry.Open()
    try { (Get-FileHash -InputStream $stream -Algorithm SHA256).Hash }
    finally { $stream.Dispose() }
}

if ($Mode -eq 'Pack') {
    $files = @{}
    Get-ChildItem -LiteralPath "${root}assets","${root}data\portraits" -Recurse -File | ForEach-Object {
        $name = $_.FullName.Substring($root.Length).Replace('\','/')
        # Versioned art is already in the executable. Keep recovery compatible.
        if ($name -match $pattern -and $name -notmatch '^assets/(portraits|materials)/edition/' -and
            $name -ne 'assets/portraits/cards_turtles.png') {
            $files[$name] = $_.FullName
        }
    }
    if ($files.Count -eq 0) { throw 'No runtime images found' }
    if (Test-Path -LiteralPath $bundle) {
        $old = [IO.Compression.ZipFile]::OpenRead($bundle)
        try {
            foreach ($entry in $old.Entries) {
                if (!$files.ContainsKey($entry.FullName)) { throw "Restore missing file first: $($entry.FullName)" }
            }
        } finally { $old.Dispose() }
    }
    $temp = "$bundle.$([guid]::NewGuid()).tmp"
    try {
        $zip = [IO.Compression.ZipFile]::Open($temp,'Create')
        try {
            foreach ($name in ($files.Keys | Sort-Object)) {
                [void][IO.Compression.ZipFileExtensions]::CreateEntryFromFile($zip,$files[$name],$name,'Optimal')
            }
        } finally { $zip.Dispose() }
        $zip = [IO.Compression.ZipFile]::OpenRead($temp)
        try {
            foreach ($name in $files.Keys) {
                if ((Read-EntryHash $zip.GetEntry($name)) -ne (Get-FileHash -LiteralPath $files[$name]).Hash) {
                    throw "Verification failed: $name"
                }
            }
        } finally { $zip.Dispose() }
        if ([IO.File]::Exists($bundle)) {
            $backup = "$bundle.bak"
            if ([IO.File]::Exists($backup)) { $backup = "$bundle.$([guid]::NewGuid()).bak" }
            [IO.File]::Replace($temp,$bundle,$backup)
        }
        else { [IO.File]::Move($temp,$bundle) }
    } finally { if ([IO.File]::Exists($temp)) { [IO.File]::Delete($temp) } }
    Write-Output "Packed and verified $($files.Count) files."
    return
}

if ($Mode -eq 'Previews') {
    $bundle = $root + 'archives\previews.zip'
    $hashes = @{}
    Import-Csv -LiteralPath ($root + 'archives\previews.csv') | ForEach-Object { $hashes[$_.Path] = $_.Hash }
    $pattern = '^(UltraAudit/([\w .-]+/)*[\w .-]+\.(png|bmp|html|zip)|Phase1/[\w.-]+\.zip)$'
}
$zip = [IO.Compression.ZipFile]::OpenRead($bundle)
$count = 0
try {
    if (!$zip.Entries.Count) { throw "Empty archive: $bundle" }
    foreach ($entry in $zip.Entries) {
        $name = $entry.FullName
        if ($Mode -eq 'Previews' -and !$name.StartsWith($Prefix,[StringComparison]::OrdinalIgnoreCase)) { continue }
        if ($name -notmatch $pattern -or $name -match '(^|/)\.+ */') { throw "Invalid archive path: $name" }
        $path = [IO.Path]::GetFullPath($root + $name)
        if (!$path.StartsWith($root,[StringComparison]::OrdinalIgnoreCase)) { throw "Invalid path: $name" }
        if ([IO.File]::Exists($path)) { continue }
        [void][IO.Directory]::CreateDirectory([IO.Path]::GetDirectoryName($path))
        $temp = "$path.$([guid]::NewGuid()).tmp"
        try {
            [IO.Compression.ZipFileExtensions]::ExtractToFile($entry,$temp)
            if ((Get-Item -LiteralPath $temp).Length -ne $entry.Length) { throw "Incomplete file: $name" }
            if ($Mode -eq 'Previews' -and (Get-FileHash -LiteralPath $temp).Hash -ne $hashes[$name]) {
                throw "Verification failed: $name"
            }
            [IO.File]::Move($temp,$path)
            $count++
        } finally { if ([IO.File]::Exists($temp)) { [IO.File]::Delete($temp) } }
    }
    Write-Output "Checked $($zip.Entries.Count) files, restored $count."
} finally { $zip.Dispose() }
