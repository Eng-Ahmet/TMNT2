# Sign staging copies with a Windows code signing key. Never export private keys.
function Initialize-EditionSigning([string]$Thumbprint) {
    if ($Thumbprint -notmatch '^[0-9a-fA-F]{40}$') { throw 'Expected a Windows certificate thumbprint.' }
    $cert=Get-ChildItem Cert:\CurrentUser\My -CodeSigningCert |
        Where-Object Thumbprint -eq $Thumbprint | Select-Object -First 1
    if (!$cert -or !$cert.HasPrivateKey -or $cert.Subject -eq $cert.Issuer -or !$cert.Verify()) {
        throw 'A trusted, valid code signing certificate with a private key in CurrentUser\My is required.'
    }
    $sdk=Join-Path ([Environment]::GetFolderPath('ProgramFilesX86')) 'Windows Kits\10\bin'
    $tool=Get-ChildItem "$sdk\*\x64\signtool.exe" | Sort-Object -Descending FullName |
        Select-Object -First 1 -ExpandProperty FullName
    if (!$tool -or (Get-AuthenticodeSignature -LiteralPath $tool).Status -ne 'Valid') {
        throw 'Install Windows SDK SignTool.'
    }
    return $tool
}

function Set-EditionSignature([string]$Path,[string]$Tool,[string]$Thumbprint) {
    # /sha1 identifies the certificate in the Windows store. Both digests use SHA-256.
    & $Tool sign /s My /sha1 $Thumbprint /fd SHA256 /tr http://ts.ssl.com /td SHA256 $Path
    if ($LASTEXITCODE) {throw "Signing failed for $Path"}
    & $Tool verify /pa /tw $Path
    if ($LASTEXITCODE) {throw "Signature verification failed for $Path"}
    $signed=Get-AuthenticodeSignature -LiteralPath $Path
    if ($signed.Status -ne 'Valid' -or $signed.SignerCertificate.Thumbprint -ne $Thumbprint -or
        !$signed.TimeStamperCertificate) { throw "Missing or unexpected publisher or timestamp for $Path" }
}
