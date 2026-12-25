# Called by workshop.cjs. Extract only the selected evidence and split existing
# atlas cells at their original pixel resolution, with no interpolation.
param([Parameter(Mandatory=$true)][string]$JobFile)
$ErrorActionPreference='Stop'
Add-Type -AssemblyName System.Drawing
Add-Type -AssemblyName System.IO.Compression.FileSystem
$root=(Get-Item -LiteralPath $JobFile).Directory.FullName + '\'
$plan=Get-Content -LiteralPath $JobFile -Raw -Encoding UTF8 | ConvertFrom-Json
function Get-WorkshopOutput([string]$relative) {
    $out=[IO.Path]::GetFullPath([IO.Path]::Combine($root,$relative))
    if (!$out.StartsWith($root,[StringComparison]::OrdinalIgnoreCase) -or [IO.File]::Exists($out)) {
        throw "Unsafe or duplicate destination $relative"
    }
    [void][IO.Directory]::CreateDirectory([IO.Path]::GetDirectoryName($out))
    return $out
}
$archive=[IO.Compression.ZipFile]::OpenRead((Resolve-Path -LiteralPath 'archives/previews.zip').Path)
try {
    foreach ($job in $plan.entries) {
        $entry=$archive.GetEntry($job.source)
        if (!$entry -or $entry.Length -ne $job.bytes -or $entry.Length -gt 64MB) {
            throw "Unexpected archived image $($job.source)"
        }
        [IO.Compression.ZipFileExtensions]::ExtractToFile($entry,(Get-WorkshopOutput $job.dest),$false)
    }
} finally { $archive.Dispose() }

foreach ($group in ($plan.cells | Group-Object source)) {
    $source=[Drawing.Bitmap]::new((Resolve-Path -LiteralPath $group.Name).Path)
    try {
        foreach ($job in $group.Group) {
            if ($source.Width -ne $job.width -or $source.Height -ne $job.height) { throw "Atlas changed at $($group.Name)" }
            $rect=[Drawing.Rectangle]::new($job.x,$job.y,$job.w,$job.h)
            $cell=$source.Clone($rect,$source.PixelFormat)
            try { $cell.Save((Get-WorkshopOutput $job.dest),[Drawing.Imaging.ImageFormat]::Png) }
            finally { $cell.Dispose() }
        }
    } finally { $source.Dispose() }
}
