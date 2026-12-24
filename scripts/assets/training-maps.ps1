# Build a single RGB preview sheet in TrainingMaps.hpp order from the engine's map replay.
param([string]$Source = 'build/training-test/UltraAudit/game',
      [string]$RaceFrames = '')
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Drawing
$target = Join-Path (Resolve-Path 'assets').Path 'training'
New-Item -ItemType Directory -Force $target | Out-Null
$maps = (Select-String 'STAGEID::ID_ST' 'src/Game/Component/GameMain/TrainingMaps.hpp').Count
if ($maps -ne 68) { throw 'Review the sheet layout for the new catalog' }
$bitmap = [Drawing.Bitmap]::new(3072,1944,[Drawing.Imaging.PixelFormat]::Format24bppRgb)
$g = [Drawing.Graphics]::FromImage($bitmap)
try {
    $g.InterpolationMode = [Drawing.Drawing2D.InterpolationMode]::HighQualityBicubic
    $rides = @(8,13,24,35,50)
    if ($RaceFrames) {
        # An isolated race replay supplies the board or ship view. Reuse
        # the 63 existing arena cells, even without the original map sweep.
        $previous = [Drawing.Image]::FromFile((Join-Path $target 'maps.png'))
        try {
            if ($previous.Width -ne $bitmap.Width -or $previous.Height -ne $bitmap.Height) { throw 'Unexpected sheet dimensions' }
            $g.DrawImageUnscaled($previous,0,0)
        } finally { $previous.Dispose() }
    }
    for ($i=0; $i -lt $maps; ++$i) {
        if ($RaceFrames) {
            $course = [array]::IndexOf($rides,$i)+1
            if (!$course) { continue }
            $folder = @(Get-ChildItem -LiteralPath $RaceFrames -Directory -Filter "track-*-$course")
            if ($folder.Count -ne 1) { throw "Expected one replay for track $course" }
            $log = Get-Content -Raw -LiteralPath (Join-Path $folder[0].FullName 'game.log')
            if (!$log.Contains("[Race] track=$i seats=") -or !$log.Contains('challenge=1')) { throw "Wrong track $i" }
            $path = Join-Path $folder[0].FullName '4-0430.png'
        } else {
            $path = (Resolve-Path (Join-Path $Source ('map-{0:D2}.bmp' -f $i))).Path
        }
        $img = [Drawing.Image]::FromFile($path)
        try {
            if ($img.Width*9 -ne $img.Height*16) { throw "Non-widescreen frame $i" }
            $cell = [Drawing.Rectangle]::new([int](384*($i%8)),[int](216*[math]::Floor($i/8)),384,216)
            if ($RaceFrames) {
                # The gameplay viewport between the two HUD strips.
                if ($img.Width -ne 2560) { throw "Expected QHD frame for track $course" }
                $g.DrawImage($img,$cell,576,380,1408,792,[Drawing.GraphicsUnit]::Pixel)
            } else { $g.DrawImage($img,$cell) }
        } finally { $img.Dispose() }
    }
    $bitmap.Save((Join-Path $target 'maps.png'), [Drawing.Imaging.ImageFormat]::Png)
} finally { $g.Dispose(); $bitmap.Dispose() }
