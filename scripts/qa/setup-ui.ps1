# Windows PowerShell, STA. Inspect the built forms without changing settings.
[CmdletBinding()]
param([string]$Folder='build/ci-release',[string]$Seed,[switch]$Preview)
$ErrorActionPreference='Stop'
Add-Type -AssemblyName System.Windows.Forms,System.Drawing,System.IO.Compression.FileSystem
[Windows.Forms.Application]::EnableVisualStyles()
$dir=(Resolve-Path -LiteralPath $Folder).Path
$scratch=[IO.Directory]::CreateDirectory((Join-Path $PWD ('build\setup-ui-'+[Guid]::NewGuid().ToString('N')))).FullName
$existing="$scratch\Installed Game"
foreach ($dirName in 'game','scripts','bin\win\d3d9\release') {
    [void][IO.Directory]::CreateDirectory("$existing\$dirName")
}
foreach ($file in 'run_tmnt2.bat','scripts\lan.ps1','bin\win\d3d9\release\TMNT2.exe') {
    [IO.File]::WriteAllText("$existing\$file",'fixture')
}
$forms=[ordered]@{'web'="$dir\GitHub-Release\Setup.exe"}
if ($Seed) {
    $z=[IO.Compression.ZipFile]::OpenRead((Resolve-Path -LiteralPath $Seed).Path)
    try { [IO.Compression.ZipFileExtensions]::ExtractToFile($z.GetEntry('Setup.exe'),"$scratch\Setup.exe",$false) }
    finally { $z.Dispose() }
    $forms['personal']="$dir\TMNT2-Setup.exe"
    $forms['portable']="$scratch\Setup.exe"
}
foreach($type in $forms.Keys) {
    $assembly=[Reflection.Assembly]::LoadFile($forms[$type])
    $name=if($type -eq 'portable'){'GameSetup'}else{'OnlineSetup'}
    $ui=[Activator]::CreateInstance($assembly.GetType($name),$true)
    try {
        $menu=$ui.Controls['SetupLanguage']
        if (!$menu -or $menu.Items.Count -ne 2){throw 'Missing language selector'}
        $box=$assembly.GetType($name).GetField('folder',[Reflection.BindingFlags]'NonPublic,Instance').GetValue($ui)
        $box.Text="$scratch\New Game"
        if ($type -eq 'web') {
            $choose=$assembly.GetType($name).GetMethod('BrowseDestination',[Reflection.BindingFlags]'Static,NonPublic')
            if ($choose.Invoke($null,@($existing)) -ne $existing -or
                $choose.Invoke($null,@("$existing\game")) -ne $existing -or
                $choose.Invoke($null,@($scratch)) -ne "$scratch\TMNT2-QHD") {throw 'Nested or incorrect install destination'}
            $boxes=@($ui.Controls | Where-Object {$_ -is [Windows.Forms.TextBox]})
            $checks=@($ui.Controls | Where-Object {$_ -is [Windows.Forms.CheckBox]})
            $shortcut=$assembly.GetType($name).GetField('shortcut',[Reflection.BindingFlags]'NonPublic,Instance').GetValue($ui)
            if ($boxes.Count -ne 1 -or $boxes[0] -ne $box -or $checks.Count -ne 1 -or
                $checks[0] -ne $shortcut -or !$shortcut.Checked) {throw 'Expected only destination and enabled desktop shortcut'}
        }
        if($Preview) {
            $ui.StartPosition='Manual'
            $ui.Location=[Drawing.Point]::new(-10000,-10000)
            $ui.ShowInTaskbar=$false
            $ui.FormBorderStyle='None'
            $ui.Show()
        }
        foreach($index in 0,1,0) {
            $menu.SelectedIndex=$index
            [Windows.Forms.Application]::DoEvents()
            $buttons=@($ui.Controls|Where-Object {$_ -is [Windows.Forms.Button]}|ForEach-Object {$_.Text})
            $arabic=@($buttons|Where-Object {$_ -match '[\u0600-\u06ff]'})
            if (!$buttons.Count -or $buttons -contains 'ZIP' -or
                ($index -eq 0 -and ($buttons -notcontains 'Install' -or $arabic.Count)) -or
                ($index -eq 1 -and $arabic.Count -ne $buttons.Count)){throw "Wrong buttons on $type"}
            if ($box.Text -ne "$scratch\New Game" -or $box.RightToLeft -ne 'No'){throw 'Changed path'}
            if ($type -eq 'web') {
                $go=$assembly.GetType($name).GetField('go',[Reflection.BindingFlags]'NonPublic,Instance').GetValue($ui)
                $newLabel=$go.Text
                $box.Text=$existing
                if ($box.Text -ne $existing -or $go.Text -eq $newLabel -or
                    (!$index -and $go.Text -ne 'Update') -or ($index -and $go.Text -notmatch '^[\u0600-\u06ff]+$')) {
                    throw 'Missing update action on existing game'
                }
                $box.Text="$scratch\New Game"
                if ($go.Text -ne $newLabel) {throw 'Failed to restore install action'}
            }
            if($Preview) {
                $box.Text='D:\Games\TMNT2-QHD'
                $language=if($index){'ar'}else{'en'}
                $ui.Refresh()
                $bmp=[Drawing.Bitmap]::new($ui.ClientSize.Width,$ui.ClientSize.Height)
                try {
                    $ui.DrawToBitmap($bmp,$ui.ClientRectangle)
                    $bmp.Save("$scratch\$type-$language.png",[Drawing.Imaging.ImageFormat]::Png)
                } finally { $bmp.Dispose() }
                $box.Text="$scratch\New Game"
            }
        }
        "PASS: $type switches English / Arabic and preserves file paths."
    } finally { $ui.Dispose() }
}
if($Preview) { $scratch }
