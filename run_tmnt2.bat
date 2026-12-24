@echo off
setlocal EnableExtensions

set "ROOT_DIR=%~dp0"
set "SRC_EXE=%ROOT_DIR%bin\win\d3d9\release\TMNT2.exe"
set "GAME_DIR=%ROOT_DIR%game"
set "DST_EXE=%GAME_DIR%\TMNT2_HD.exe"
set "BAK_EXE=%GAME_DIR%\TMNT2_original.exe"

if not exist "%SRC_EXE%" (
    echo [ERROR] Built TMNT2.exe not found:
    echo   %SRC_EXE%
    echo.
    echo Build it first with:
    echo   cmake --build "%ROOT_DIR%build\win_vs2026" --config Release --target TMNT2
    pause
    exit /b 1
)

if not exist "%GAME_DIR%\TMNT.DAT" (
    echo [ERROR] Game runtime folder or TMNT.DAT not found:
    echo   %GAME_DIR%
    echo.
    echo Place the original PC game assets ^(TMNT.DAT, TMNTE.DAT, WaveData.bin, SeData.bin, TrSeData.bin, TMNT2V*.DAT^) into:
    echo   %GAME_DIR%
    pause
    exit /b 1
)

powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%ROOT_DIR%scripts\assets\images.ps1" Ensure
if errorlevel 1 (
    echo [ERROR] Could not restore game images. Check archives\runtime-images.zip.
    pause
    exit /b 1
)

REM Backup original TMNT2.exe once if not already backed up
if not exist "%BAK_EXE%" (
    if exist "%GAME_DIR%\TMNT2.exe" (
        echo Backing up original TMNT2.exe to TMNT2_original.exe ...
        copy /Y "%GAME_DIR%\TMNT2.exe" "%BAK_EXE%" >nul
    )
)

echo Copying newly built TMNT2.exe into game\ ...
copy /Y "%SRC_EXE%" "%DST_EXE%" >nul
if errorlevel 1 (
    echo [ERROR] Failed to copy TMNT2.exe. Make sure the game is not already running.
    pause
    exit /b 1
)

echo Starting TMNT 2: Battle Nexus - Expanded Edition ^(windowed debug-log mode^)...
cd /d "%GAME_DIR%"
set "AA=-msaa4"
set "DETAIL=-detail2x"
if /I "%~1"=="native" set "DETAIL=-native"
if /I "%~1"=="noaa" set "AA="
start "" "%DST_EXE%" -wnd -noeval -dbg %AA% %DETAIL%

endlocal
exit /b 0
