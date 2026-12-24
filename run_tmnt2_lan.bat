@echo off
setlocal
cd /d "%~dp0"
echo Direct LAN / Wi-Fi - open this launcher on each of 2 to 4 PCs.
echo Keep this window open while playing.
call "%~dp0run_tmnt2.bat" lan
exit /b %errorlevel%
