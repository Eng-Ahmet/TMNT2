# Windows network entry point. Keep the public ZIP compatible with the
# original nine-file bootstrapper and never replace the running launcher.
[CmdletBinding()]
param([switch]$CheckOnly,[switch]$CheckUpdates,[switch]$LibraryOnly)
$ErrorActionPreference='Stop'
$repository='Eng-Ahmet/TMNT2'
$codeRoot=Split-Path -Parent $PSScriptRoot
$root=if ($env:TMNT2_INSTALL_ROOT) {$env:TMNT2_INSTALL_ROOT} else {$codeRoot}
$store=Join-Path $root 'build\updates'
$allowed=@('run_tmnt2.bat','run_tmnt2_lan.bat','run_tmnt2_online.bat','scripts/assets/images.ps1',
           'scripts/lan.ps1','bin/win/d3d9/release/TMNT2.exe','build/kora-target/release/tmnt-lan.exe',
           'build/kora-target/release/tmnt-session.exe','build/kora-target/release/vcruntime140.dll')
$limit=128MB

# Starting powershell.exe through a batch file can inherit a PowerShell 7
# module path which omits the Windows PowerShell Get-FileHash function.
function Get-ReleaseHash([string]$Path) {
    $stream=[IO.File]::OpenRead($Path)
    try {
        $sha=[Security.Cryptography.SHA256]::Create()
        try { return [BitConverter]::ToString($sha.ComputeHash($stream)).Replace('-','') }
        finally { $sha.Dispose() }
    } finally { $stream.Dispose() }
}

function Read-ReleaseInfo {
    $request=[Net.HttpWebRequest]::Create("https://api.github.com/repos/$repository/releases/latest")
    $request.UserAgent='TMNT2-Windows-Launcher'
    $request.AllowAutoRedirect=$false
    $request.Timeout=5000
    $request.ReadWriteTimeout=5000
    $response=$request.GetResponse()
    try {
        if ([int]$response.StatusCode -ne 200) {throw 'No release metadata'}
        $reader=[IO.StreamReader]::new($response.GetResponseStream())
        $chars=[char[]]::new(1MB)
        $n=$reader.ReadBlock($chars,0,$chars.Length)
        if ($n -eq $chars.Length) {throw 'Oversized release metadata'}
        return ([string]::new($chars,0,$n) | ConvertFrom-Json)
    } finally { $response.Dispose() }
}

function Save-ReleaseAsset([uri]$Uri,[string]$Path,[long]$Length) {
    for ($i=0;$i -lt 5;$i++) {
        if ($Uri.Scheme -ne 'https' -or !$Uri.IsDefaultPort -or $Uri.UserInfo -or
            ($Uri.Host -ne 'github.com' -and !$Uri.Host.EndsWith('.githubusercontent.com'))) {
            throw 'Unexpected release host'
        }
        $request=[Net.HttpWebRequest]::Create($Uri)
        $request.AllowAutoRedirect=$false
        $request.UserAgent='TMNT2-Windows-Launcher'
        $request.Timeout=12000
        $request.ReadWriteTimeout=15000
        $response=$request.GetResponse()
        try {
            if ([int]$response.StatusCode -in 301,302,303,307,308) {
                $Uri=[uri]::new($Uri,$response.Headers['Location'])
                continue
            }
            if ([int]$response.StatusCode -ne 200) {throw 'Unexpected HTTP status'}
            $source=$response.GetResponseStream()
            $output=[IO.File]::Open($Path,'CreateNew','Write','None')
            try { Copy-BoundedStream $source $output $Length } finally { $output.Dispose() }
            return
        } finally { $response.Dispose() }
    }
    throw 'Too many download redirects'
}

function Copy-BoundedStream($Source,$Output,[long]$Length) {
    $buffer=[byte[]]::new(65536)
    while (($n=$Source.Read($buffer,0,$buffer.Length)) -gt 0) {
        $Length-=$n
        if ($Length -lt 0) {throw 'Oversized file'}
        $Output.Write($buffer,0,$n)
    }
    if ($Length -ne 0) {throw 'Truncated file'}
}

function Expand-Release([string]$ZipFile,[string]$Destination,[string]$Tag,[string]$Digest) {
    Add-Type -AssemblyName System.IO.Compression.FileSystem
    $archive=[IO.Compression.ZipFile]::OpenRead($ZipFile)
    try {
        $seen=@{}
        $remaining=$limit
        foreach ($entry in $archive.Entries) {
            $name=$entry.FullName
            if ($allowed -cnotcontains $name -or $seen.ContainsKey($name) -or
                $entry.Length -le 0 -or $entry.Length -gt $remaining) {throw 'Invalid update entry'}
            $remaining-=$entry.Length
            $seen[$name]=$true
        }
        if ($seen.Count -ne $allowed.Count) {throw 'Incomplete update'}
        $manifest=@($Tag,$Digest)
        foreach ($name in $allowed) {
            $path=Join-Path $Destination $name
            [void][IO.Directory]::CreateDirectory([IO.Path]::GetDirectoryName($path))
            $entry=$archive.GetEntry($name)
            $source=$entry.Open()
            try {
                $file=[IO.File]::Open($path,'CreateNew','Write','None')
                try { Copy-BoundedStream $source $file $entry.Length } finally { $file.Dispose() }
            } finally { $source.Dispose() }
            $manifest+=Get-ReleaseHash $path
        }
        [IO.File]::WriteAllLines((Join-Path $Destination 'release.txt'),[string[]]$manifest,[Text.Encoding]::ASCII)
    } finally { $archive.Dispose() }
}

function Read-InstalledRelease([string]$Path) {
    try {
        $lines=[IO.File]::ReadAllLines((Join-Path $Path 'release.txt'))
        if ($lines.Count -ne $allowed.Count+2 -or $lines[0] -cnotmatch '^v\d+\.\d+\.\d+$' -or
            $lines[1] -notmatch '^[a-f0-9]{64}$') {return}
        for ($i=0;$i -lt $allowed.Count;$i++) {
            $file=Join-Path $Path $allowed[$i]
            if ((Get-ReleaseHash $file) -ne $lines[$i+2]) {return}
        }
        return [pscustomobject]@{Version=[version]$lines[0].Substring(1);Digest=$lines[1]}
    } catch {return}
}

function Invoke-GameUpdate {
    $current=Join-Path $store 'current'
    $previous=Join-Path $store 'previous'
    $selected=Read-InstalledRelease $current
    $stage=$null
    $download=$null
    try {
        if (!$selected -and (Read-InstalledRelease $previous)) {
            if ([IO.Directory]::Exists($current)) {
                [IO.Directory]::Move($current,(Join-Path $store ("invalid-"+[guid]::NewGuid().ToString('N'))))
            }
            [IO.Directory]::Move($previous,$current)
            $selected=Read-InstalledRelease $current
        }
        $local=$selected
        # Setup can upgrade the base in place while an earlier startup
        # update is still cached. Prefer that base even when offline.
        $stamp=Join-Path $store 'base.txt'
        if (!(Test-Path -LiteralPath $stamp)) { $stamp=Join-Path $store 'preview.txt' }
        if (Test-Path -LiteralPath $stamp) {
            $lines=[IO.File]::ReadAllLines($stamp)
            if ($lines.Count -eq 2 -and $lines[0] -cmatch '^v\d+\.\d+\.\d+$' -and $lines[1] -match '^[a-f0-9]{64}$') {
                $baseVersion=[version]$lines[0].Substring(1)
                if (!$local -or $baseVersion -ge $local.Version) {
                    $local=[pscustomobject]@{Version=$baseVersion;Digest=$lines[1]}
                    $selected=$null
                }
            }
        }
        [Net.ServicePointManager]::SecurityProtocol=[Net.SecurityProtocolType]::Tls12
        Write-Host "[Update] Checking $repository..."
        $release=Read-ReleaseInfo
        $tag=[string]$release.tag_name
        if ($tag -cnotmatch '^v(0|[1-9]\d*)\.(0|[1-9]\d*)\.(0|[1-9]\d*)$' -or
            $release.draft -or $release.prerelease) {throw 'Not a stable version'}
        $version=[version]$tag.Substring(1)
        $assets=@($release.assets | Where-Object { $_.name -ceq 'TMNT2-Update.zip' })
        $url="https://github.com/$repository/releases/download/$tag/TMNT2-Update.zip"
        if ($assets.Count -ne 1 -or $assets[0].browser_download_url -cne $url -or
            $assets[0].digest -notmatch '^sha256:[a-f0-9]{64}$' -or
            [long]$assets[0].size -le 0 -or [long]$assets[0].size -gt $limit) {throw 'Invalid release manifest'}
        $digest=$assets[0].digest.Substring(7)
        if ($local -and $version -le $local.Version) {
            if ($version -eq $local.Version -and $local.Digest -ne $digest) {throw 'Published version changed unexpectedly'}
            if (!$selected -and (Split-Path -Leaf $stamp) -eq 'preview.txt') {
                Write-Host "[Update] Local preview. Last stable release v$($local.Version)."
            } else { Write-Host "[Update] Installed v$($local.Version)." }
        } else {
            Write-Host "[Update] Downloading and verifying $tag..."
            $id=[guid]::NewGuid().ToString('N')
            $stage=Join-Path $store "stage-$id"
            $download=Join-Path $store "$id.zip"
            [void][IO.Directory]::CreateDirectory($stage)
            Save-ReleaseAsset $url $download $assets[0].size
            if ((Get-ReleaseHash $download) -ne $digest) {throw 'SHA-256 mismatch'}
            Expand-Release $download $stage $tag $digest
            if (!(Read-InstalledRelease $stage)) {throw 'Staged update failed verification'}
            if ([IO.Directory]::Exists($current)) {
                if ([IO.Directory]::Exists($previous)) {
                    [IO.Directory]::Move($previous,(Join-Path $store "older-$id"))
                }
                [IO.Directory]::Move($current,$previous)
            }
            try { [IO.Directory]::Move($stage,$current) }
            catch {
                if ($selected -and ![IO.Directory]::Exists($current)) {[IO.Directory]::Move($previous,$current)}
                throw
            }
            $selected=Read-InstalledRelease $current
            Write-Host "[Update] Activated $tag."
        }
    } catch {
        Write-Warning "Update unavailable ($($_.Exception.Message)). Keeping the installed version."
    } finally {
        if ($download -and [IO.File]::Exists($download)) {try {[IO.File]::Delete($download)} catch {}}
    }
    return [bool]($selected -and [IO.Directory]::Exists($current))
}

if ($LibraryOnly) {return}
if ($CheckUpdates) {
    if ($env:TMNT2_LOCAL_BUILD -eq '1') {exit 0}
    [void][IO.Directory]::CreateDirectory($store)
    try { $lock=[IO.File]::Open((Join-Path $store 'check.lock'),'OpenOrCreate','ReadWrite','None') }
    catch { Write-Warning 'An update check is already running.'; exit 20 }
    try { $active=Invoke-GameUpdate } finally { $lock.Dispose() }
    if ($active) {exit 10}
    exit 0
}

# Ordinary in-game LAN launch after deployment.
$launcher = Join-Path $codeRoot 'build\kora-target\release\tmnt-lan.exe'
if (!(Test-Path -LiteralPath $launcher)) { throw 'Build LAN with scripts\build-online.ps1 first.' }
Push-Location -LiteralPath (Join-Path $root 'game')
try {
    # Campaign records are separate from binary and retail data checks.
    $sha = [Security.Cryptography.SHA256]::Create()
    try {
        $parts = foreach ($file in $launcher,'TMNT2_HD.exe','TMNT.DAT','TMNTE.DAT') {
            $stream = [IO.File]::OpenRead((Resolve-Path -LiteralPath $file).Path)
            try { [BitConverter]::ToString($sha.ComputeHash($stream)).Replace('-','') }
            finally { $stream.Dispose() }
        }
        $hash = $sha.ComputeHash([Text.Encoding]::ASCII.GetBytes(($parts -join '|')))
        $env:TMNT_LAN_BUILD = [BitConverter]::ToString($hash).Replace('-','')
    } finally { $sha.Dispose() }
    $addresses = foreach ($adapter in [Net.NetworkInformation.NetworkInterface]::GetAllNetworkInterfaces()) {
        if ($adapter.OperationalStatus -ne 'Up' -or
            $adapter.NetworkInterfaceType -notin 'Ethernet','Wireless80211','GigabitEthernet','FastEthernetT','FastEthernetFx') { continue }
        foreach ($item in $adapter.GetIPProperties().UnicastAddresses) {
            if ($item.Address.AddressFamily -ne 'InterNetwork' -or !$item.IPv4Mask) { continue }
            $ip = $item.Address.ToString()
            if ($ip -match '^(10\.|192\.168\.|172\.(1[6-9]|2[0-9]|3[01])\.|169\.254\.)') { $ip + '/' + $item.IPv4Mask.ToString() }
        }
    }
    $env:TMNT_LAN_IPS = @($addresses) -join ','
    if ($CheckOnly) {
        Write-Output "Installation checked. Local address choices: $(@($addresses).Count)"
    } else {
        & $launcher
        if ($LASTEXITCODE -in 43,44) { exit $LASTEXITCODE }
        if ($LASTEXITCODE) { throw 'The LAN launcher stopped unexpectedly.' }
    }
} finally {
    Pop-Location
}
