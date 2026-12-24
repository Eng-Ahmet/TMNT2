param([Parameter(Mandatory=$true)][string]$Output)
$ErrorActionPreference='Stop'
$compiler=Join-Path $env:WINDIR 'Microsoft.NET\Framework64\v4.0.30319\csc.exe'
& $compiler /nologo /target:winexe /platform:x64 /optimize+ /codepage:65001 "/out:$Output" /win32icon:src\System\PC\expanded.ico /reference:System.Windows.Forms.dll scripts\installer\Play.cs
if ($LASTEXITCODE) {throw 'Game launcher build failed.'}
