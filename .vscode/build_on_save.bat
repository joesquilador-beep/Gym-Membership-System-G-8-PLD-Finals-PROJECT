
@echo off

call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul

if errorlevel 1 exit /b 1

if not exist "%~dp1build" mkdir "%~dp1build"

cl /EHsc /Zi /nologo "%~1" /Fe:"%~dp1build\%~n1.exe"

exit /b %errorlevel%
