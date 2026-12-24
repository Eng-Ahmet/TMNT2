# Windows PowerShell, STA. Inspect the built forms without changing settings.
[CmdletBinding()]
param([string]$Folder='build/ci-release',[string]$Seed,[switch]$Preview)
$ErrorActionPreference='Stop'
Add-Type -AssemblyName System.Windows.Forms,System.Drawing,System.IO.Compression.FileSystem
[Windows.Forms.Application]::EnableVisualStyles()
$dir=(Resolve-Path -LiteralPath $Folder).Path
$scratch=[IO.Directory]::CreateDirectory((Join-Path $PWD ('build\setup-ui-'+[Guid]::NewGuid().ToString('N')))).FullName
$forms=[ordered]@{'web'="$dir\GitHub-Release\Setup-Online.exe"}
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
        $box.Text='D:\Games\TMNT2-QHD'
        if($type -eq 'web') {
            $source=$assembly.GetType($name).GetField('source',[Reflection.BindingFlags]'NonPublic,Instance').GetValue($ui)
            $source.Text='D:\Games\Original\game'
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
            if ($box.Text -ne 'D:\Games\TMNT2-QHD' -or $box.RightToLeft -ne 'No' -or
                ($type -eq 'web' -and $source.Text -ne 'D:\Games\Original\game')){throw 'Changed path'}
            if($Preview) {
                $language=if($index){'ar'}else{'en'}
                $ui.Refresh()
                $bmp=[Drawing.Bitmap]::new($ui.ClientSize.Width,$ui.ClientSize.Height)
                try {
                    $ui.DrawToBitmap($bmp,$ui.ClientRectangle)
                    $bmp.Save("$scratch\$type-$language.png",[Drawing.Imaging.ImageFormat]::Png)
                } finally { $bmp.Dispose() }
            }
        }
        "PASS: $type switches English / Arabic and preserves file paths."
    } finally { $ui.Dispose() }
}
if($Preview) { $scratch }
