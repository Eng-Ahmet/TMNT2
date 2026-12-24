# From the project root after compiling tests/OfflineTextures.cpp.
$ErrorActionPreference='Stop'
$parts=@('player turtles_leo','player turtles_rap','player turtles_mic','player turtles_don','player cas','player slush','player Splinter','player karai.2_tx','enemy076 foot_elt','enemy083 hun','enemy085 usagi_tx','enemy090 s_shr')
$keys=@{}
Import-Csv remaster/inventory.csv | Where-Object { $_.usage -eq 'RW_IMAGE' -and $_.file -eq 'game/TMNT.DAT' -and $_.dimensions -eq '256x256' -and $_.bytes -eq '66600' } | ForEach-Object {
    $id="$($_.set_or_rig) $($_.name)"
    if (($id -cin $parts) -and !$keys.ContainsKey($id)) { $keys[$id]=$_.offset }
}
if ($keys.Count -ne 12) {throw 'Expected all 12 skins.'}
$rows=foreach ($k in $parts) {"$k $($keys[$k])"}
Push-Location 'build/visual-pass'
try {
    $rows | & .\OfflineTextures.exe --roster > roster.log
    $code=$LASTEXITCODE
    Get-Content roster.log -First 13
    if ($code -ne 0) {throw "OfflineTextures failed with $code"}
} finally { Pop-Location }
