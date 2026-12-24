# From the project root after running the offline raster harness under UltraAudit/live.
$ErrorActionPreference='Stop'
$root='UltraAudit/live'
$jobs=Get-Content "$root/jobs.json" -Raw | ConvertFrom-Json
$results=@(Get-Content "$root/offline.log" | Where-Object { $_ -match '^\d+,' })
if ($jobs.Count -ne $results.Count) { throw 'Incomplete raster run' }
$lookup=@{}
$images=@{}
for ($i=0; $i -lt $results.Count; ++$i) {
    $job=$jobs[$i]
    $key=($job.file+'|'+$job.set+'|'+$job.name)
    $v=$results[$i].Split(',')
    if ([int]$v[0] -ne $i+1) {throw $key}
    $lookup[$key]=$v
}
$roles=@('Protected','HUD/item sheet','Surface or skin','Particle','Interface','Fixed UI')
$rows=foreach ($r in (Import-Csv "$root/QHD-assets.csv")) {
    $file=$r.original.Substring(3)
    $v=$lookup[($file+'|'+$r.set+'|'+$r.texture)]
    if (!$v) {throw "$file $($r.texture)"}
    $images[$file]=$true
    $final=$v[3]+'x'+$v[4]
    if ([int]$v[3] -ne [int]$r.width*[int]$v[2] -or [int]$v[4] -ne [int]$r.height*[int]$v[2]) {throw $file}
    $changed=([int]$v[2] -gt 1 -or [int]$v[1] -eq 5)
    [pscustomobject]@{
        image=$file; archive=$r.archive; package=$r.package; offset=$r.offset; dictionary=$r.set; texture=$r.texture
        source=$r.input; offline=$final; aspect=$r.aspect; bits=$r.bitsPerPixel; alpha=$r.alphaMetadata
        animation=$r.containerAnimation; layout=$r.layout; tiling=$r.tiling; role=$(if ($v[1] -eq 5) {$r.set} else {$r.role})
        route=$roles[[int]$v[1]]; destination='TextureDetail.inl'; job=$v[0]; rgbDelta=$v[5]; alphaDelta=$v[6]
        status=$(if ($changed) {'INTEGRATED'} else {'INSPECTED'}); scene='NOT INSPECTED'
    }
}
foreach ($image in Get-ChildItem UltraAudit/Images -Recurse -File) {
    $file='Images/'+$image.Name
    if ($images[$file]) {continue}
    $target='assets/portraits/'+$image.Name
    if ($image.Name -notlike 'cards_*.png' -or (Get-FileHash $target).Hash -ne (Get-FileHash $image.FullName).Hash) {throw $file}
    $b=[Drawing.Bitmap]::new($image.FullName)
    if ($b.Width -ne 1254 -or $b.Height -ne 1254 -or $b.PixelFormat -ne 'Format32bppArgb') {throw $file}
    $b.Dispose()
    $rows+=[pscustomobject]@{image=$file;source='1254x1254';offline='1254x1254';aspect='1:1';bits=32;alpha='alpha channel'
        animation='static file'; layout='two portraits, PortraitFrame.hpp'; tiling='no';role='Selection'; route='SelectionArt.inl'
        destination=$target;job='SHA256 match';status='INTEGRATED';scene='NOT INSPECTED'}
}
$rows | Export-Csv 'UltraAudit/QHD-check.csv' -Encoding utf8
$rows | Group-Object route,status | Format-Table Count,Name

