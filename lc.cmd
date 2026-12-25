@echo off
setlocal EnableExtensions
set "PYTHONUTF8=1"
where py >nul 2>nul
if errorlevel 1 goto use_python
py -3 "%~dp0lc" %*
exit /b %errorlevel%

:use_python
where python >nul 2>nul
if errorlevel 1 goto no_python
python "%~dp0lc" %*
exit /b %errorlevel%

:no_python
echo Error: Python 3 was not found. Install Python 3 and add it to PATH. 1>&2
exit /b 9009
