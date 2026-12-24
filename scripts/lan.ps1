# Called by run_tmnt2.bat after the normal image check and deployment.
[CmdletBinding()]
param([switch]$CheckOnly)
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$launcher = Join-Path $root 'build\kora-target\release\tmnt-lan.exe'
if (!(Test-Path -LiteralPath $launcher)) { throw 'Build LAN with scripts\build-online.ps1 first.' }
Push-Location (Join-Path $root 'game')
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
