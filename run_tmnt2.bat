@echo off
setlocal EnableExtensions

set "SRC_EXE=C:\Users\ahahm\Desktop\TMNT\tmnt2\bin\win\d3d9\release\TMNT2.exe"
set "GAME_DIR=C:\Users\ahahm\Desktop\TMNT\TMNT.Collection[wifi4games.com]\Teenage_Mutant_Ninja_Turtles_2_Battle_Nexus\Teenage_Mutant_Ninja_Turtles_2_Battle_Nexus\Game Files"
set "DST_EXE=%GAME_DIR%\TMNT2.exe"
set "BAK_EXE=%GAME_DIR%\TMNT2_original.exe"

if not exist "%SRC_EXE%" (
    echo [ERROR] Built TMNT2.exe not found:
    echo   %SRC_EXE%
    pause
    exit /b 1
)

if not exist "%GAME_DIR%\TMNT.DAT" (
    echo [ERROR] Game Files folder or TMNT.DAT not found:
    echo   %GAME_DIR%
    pause
    exit /b 1
)

REM Backup original TMNT2.exe once
if not exist "%BAK_EXE%" (
    if exist "%DST_EXE%" (
        echo Backing up original TMNT2.exe to TMNT2_original.exe ...
        copy /Y "%DST_EXE%" "%BAK_EXE%" >nul
    )
)

echo Copying newly built TMNT2.exe to Game Files folder...
copy /Y "%SRC_EXE%" "%DST_EXE%" >nul
if errorlevel 1 (
    echo [ERROR] Failed to copy TMNT2.exe. Make sure the game is not already running.
    pause
    exit /b 1
)

echo Starting TMNT2 in windowed debug-log mode...
cd /d "%GAME_DIR%"
start "" "%DST_EXE%" -wnd -noeval -dbg

endlocal
exit /b 0
