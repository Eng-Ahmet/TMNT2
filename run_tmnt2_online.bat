@echo off
setlocal
cd /d "%~dp0"
call "%~dp0run_tmnt2_lan.bat"
exit /b %errorlevel%
