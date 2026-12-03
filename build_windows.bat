@echo off
rem Compila N00000 V.59.vst3 en Windows. Requisitos: Visual Studio 2022 (o Build Tools) con "Desarrollo para el escritorio con C++", CMake y Git.
setlocal
cd /d "%~dp0"
if not exist deps mkdir deps
if not exist deps\nuget.exe powershell -Command "Invoke-WebRequest https://dist.nuget.org/win-x86-commandline/latest/nuget.exe -OutFile deps\nuget.exe" || goto :error
if not exist deps\webview2 deps\nuget.exe install Microsoft.Web.WebView2 -Version 1.0.3485.44 -OutputDirectory deps\webview2 || goto :error
cmake -S plugin -B build -G "Visual Studio 17 2022" -A x64 "-DJUCE_WEBVIEW2_PACKAGE_LOCATION=%CD%\deps\webview2" || goto :error
cmake --build build --config Release --parallel || goto :error
echo.
echo Compilado: build\N00000_artefacts\Release\VST3\N00000 V.59.vst3
echo Para instalarlo, ejecuta instalar_vst3.bat como administrador.
exit /b 0
:error
echo.
echo La compilacion ha fallado. Copia el texto del error y revisalo con LEEME.md.
exit /b 1
