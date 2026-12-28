@echo off
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0preparar_datos.ps1" %*
pause
