@echo off
title Saving to GitHub
cd /d "%~dp0"
set "PY="
for %%P in (python.exe py.exe) do if not defined PY %%P -c "import sys" >nul 2>nul && set "PY=%%P"
if not defined PY if exist C:\Python314\python.exe set "PY=C:\Python314\python.exe"
if not defined PY (echo Python was not found. Install it from python.org & pause & exit /b 1)
%PY% tools\sync.py %*
echo.
pause
