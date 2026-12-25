@echo off
setlocal EnableExtensions DisableDelayedExpansion

REM Do not modify the running script. A verified release is a separate
REM code directory, while game data, images and saves stay at the install root.
if not defined TMNT2_INSTALL_ROOT (
    set "TMNT2_INSTALL_ROOT=%~dp0"
    powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%~dp0scripts\lan.ps1" -CheckUpdates
    if errorlevel 11 exit /b 1
    if errorlevel 10 "%~dp0build\updates\current\run_tmnt2.bat" %*
)
set "CODE_DIR=%~dp0"
set "ROOT_DIR=%TMNT2_INSTALL_ROOT%"
set "SRC_EXE=%CODE_DIR%bin\win\d3d9\release\TMNT2.exe"
set "GAME_DIR=%ROOT_DIR%game"
set "DST_EXE=%GAME_DIR%\TMNT2_HD.exe"
set "BAK_EXE=%GAME_DIR%\TMNT2_original.exe"

echo TMNT 2 / Expanded Edition   -   Unofficial PC mod by Ahmet Asaad Hammoud ^(Eng-Ahmet^)
echo https://github.com/Eng-Ahmet/TMNT2
echo Original game, characters and trademarks belong to their respective owners.
echo.

if not exist "%SRC_EXE%" (
    echo [ERROR] Built TMNT2.exe not found:
    echo   "%SRC_EXE%"
    echo.
    echo Build it first with:
    echo   cmake --build "%ROOT_DIR%build\win_vs2026" --config Release --target TMNT2
    pause
    exit /b 1
)

if not exist "%GAME_DIR%\TMNT.DAT" (
    echo [ERROR] Game runtime folder or TMNT.DAT not found:
    echo   "%GAME_DIR%"
    echo.
    echo Place the original PC game assets ^(TMNT.DAT, TMNTE.DAT, WaveData.bin, SeData.bin, TrSeData.bin, TMNT2V*.DAT^) into:
    echo   "%GAME_DIR%"
    pause
    exit /b 1
)

powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%CODE_DIR%scripts\assets\images.ps1" Ensure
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

echo Starting TMNT 2: Battle Nexus - Expanded Edition ...
cd /d "%GAME_DIR%" || exit /b 1
set "AA=-msaa4"
set "DETAIL=-detail2x -sharp"
set "DISPLAY_MODE=-desktop"
if /I "%~1"=="qhd" set "DISPLAY_MODE=-qhd"
if /I "%~1"=="windowed" set "DISPLAY_MODE="
if /I "%~1"=="safe" (
    set "AA="
    set "DETAIL="
    set "TMNT2_SAFE_VIDEO=1"
)
if /I "%~1"=="native" set "DETAIL=-native"
if /I "%~1"=="noaa" set "AA="
if /I "%~1"=="soft" set "DETAIL=-detail2x"
set "LAN_BUTTON="
if exist "%CODE_DIR%build\kora-target\release\tmnt-lan.exe" set "LAN_BUTTON=-lanavailable"
set "TMNT_LAN_DISCONNECTED="
if /I "%~1"=="lan" goto lan
if /I "%~1"=="online" if "%~2"=="" goto lan
if /I "%~1"=="online" goto online
if /I "%~1"=="stream" goto online
:offline
set "TMNT_LAN_DISCONNECTED="
start "" /wait "%DST_EXE%" -wnd -noeval -dbg %DISPLAY_MODE% %AA% %DETAIL% %LAN_BUTTON%
if "%errorlevel%"=="42" goto lan
if not "%errorlevel%"=="0" exit /b %errorlevel%

endlocal
exit /b 0

:lan
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%CODE_DIR%scripts\lan.ps1"
if "%errorlevel%"=="43" goto offline
if "%errorlevel%"=="44" (
    set "TMNT_LAN_DISCONNECTED=1"
    goto lan
)
if errorlevel 1 (
    echo Check that both the game and LAN launcher have been built.
    pause
    exit /b 1
)
endlocal
exit /b 0

:online
set "HOST_EXE=%CODE_DIR%build\kora-target\release\tmnt-session.exe"
if not exist "%HOST_EXE%" (
    echo Build the server from the repository root with scripts\build-online.ps1
    pause
    exit /b 1
)
set "GUEST=-guestqhd"
if /I "%~3"=="compact" set "GUEST="
echo Player 2 needs the private invite in this console. Keep it open.
"%HOST_EXE%" "%~2" -wnd -noeval -dbg %DISPLAY_MODE% %AA% %DETAIL% %GUEST%
if errorlevel 1 (
    echo Host failed. Check your private IPv4 address and TCP port 7582.
    pause
    exit /b 1
)
endlocal
exit /b 0
