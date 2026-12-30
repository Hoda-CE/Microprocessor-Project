@echo off
setlocal enabledelayedexpansion
cd /d "%~dp0"

where ml >nul 2>&1
if not errorlevel 1 goto :have_tools

if not exist "%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" goto :no_vswhere

set "VSINSTALL="
pushd "%ProgramFiles(x86)%\Microsoft Visual Studio\Installer"
for /f "usebackq tokens=*" %%i in (`vswhere.exe -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSINSTALL=%%i"
popd

if "%VSINSTALL%"=="" goto :no_vs
call "%VSINSTALL%\VC\Auxiliary\Build\vcvars32.bat"
if errorlevel 1 goto :vcvars_fail

:have_tools
if not exist build mkdir build
del /q build\*.obj 2>nul

set OBJS=
for %%f in (*.asm) do (
    echo Assembling %%f...
    ml /nologo /c /coff /Fo"build\%%~nf.obj" "%%f"
    if errorlevel 1 goto :asm_fail
    set OBJS=!OBJS! "build\%%~nf.obj"
)

echo Compiling and linking...
cl /nologo /EHsc /O2 /MT /Fe"build\CPU_Analyzer.exe" /Fobuild\ *.cpp !OBJS!
if errorlevel 1 goto :cl_fail

echo.
echo Build succeeded: build\CPU_Analyzer.exe
echo.
"build\CPU_Analyzer.exe"
pause
exit /b 0

:no_vswhere
echo Visual Studio Installer not found.
pause
exit /b 1

:no_vs
echo MSVC x86 build tools not found.
pause
exit /b 1

:vcvars_fail
echo Failed to initialize vcvars32.bat.
pause
exit /b 1

:asm_fail
echo Assembly failed.
pause
exit /b 1

:cl_fail
echo Compile or link failed.
pause
exit /b 1
