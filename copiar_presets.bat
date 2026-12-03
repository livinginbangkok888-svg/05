@echo off
rem Copia la carpeta Presets\ de este proyecto a la carpeta de presets del plugin (Documentos\N00000 V.59\Presets). No borra nada.
set "DEST=%USERPROFILE%\Documents\N00000 V.59\Presets"
if not exist "%~dp0Presets" ( echo No encuentro la carpeta Presets junto a este archivo. & pause & exit /b 1 )
if not exist "%DEST%" mkdir "%DEST%"
xcopy "%~dp0Presets" "%DEST%" /E /I /Y /Q
echo.
echo Listo: presets copiados a %DEST%
pause
