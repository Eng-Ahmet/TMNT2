@echo off
setlocal EnableExtensions DisableDelayedExpansion
cd /d "%~dp0" || exit /b 1
call .\run_tmnt2_lan.bat
exit /b %errorlevel%
