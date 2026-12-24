@echo off
setlocal
cd /d "%~dp0..\..\UltraAudit\live" || exit /b 1
call "C:\Program Files\Microsoft Visual Studio\18\Community\Common7\Tools\VsDevCmd.bat" -arch=x86 -no_logo || exit /b 1
cl /nologo /EHsc /std:c++17 /O2 /I..\..\src\Game\System\Texture /I..\..\vendor\rwsdk37\win\include\d3d9 ..\..\tests\OfflineTextures.cpp gdiplus.lib || exit /b 1
OfflineTextures.exe < jobs.txt > offline.log || exit /b 1
cd ..\..
pwsh -NoProfile -File scripts\remaster\qhd-check.ps1
