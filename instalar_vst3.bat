@echo off
rem Copia el plugin a la carpeta estandar de VST3. Ejecutar con clic derecho > "Ejecutar como administrador".
cd /d "%~dp0"
set SRC=build\N00000_artefacts\Release\VST3\N00000 V.59.vst3
if not exist "%SRC%" set SRC=N00000 V.59.vst3
if not exist "%SRC%" ( echo No encuentro "N00000 V.59.vst3". Compila primero o pon este .bat junto a la carpeta .vst3. & pause & exit /b 1 )
xcopy /E /I /Y "%SRC%" "%CommonProgramFiles%\VST3\N00000 V.59.vst3" || ( echo Fallo al copiar: ejecuta este archivo como administrador. & pause & exit /b 1 )
echo Instalado en %CommonProgramFiles%\VST3\N00000 V.59.vst3
pause
