@echo off
setlocal
set "ROOT=%~dp0"
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
set "MSBUILD="
set "OLD_CP="

rem vswhere outputs UTF-8; use UTF-8 code page so non-ASCII VS paths survive the pipe.
for /f "tokens=2 delims=:" %%a in ('%SystemRoot%\System32\chcp.com') do set "OLD_CP=%%a"
%SystemRoot%\System32\chcp.com 65001 >nul 2>&1

if exist "%VSWHERE%" (
    for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.Component.MSBuild -find MSBuild\**\Bin\MSBuild.exe`) do set "MSBUILD=%%i"
)

if not defined MSBUILD (
    where msbuild >nul 2>&1
    if errorlevel 1 (
        if defined OLD_CP %SystemRoot%\System32\chcp.com %OLD_CP% >nul 2>&1
        echo [ERROR] MSBuild not found. Install Visual Studio with C++ tools.
        exit /b 1
    )
    set "MSBUILD=msbuild"
)

"%MSBUILD%" "%ROOT%game.slnx" /p:Configuration=Release /p:Platform=x64 /m /nologo /v:minimal
set "CODE=%ERRORLEVEL%"
if defined OLD_CP %SystemRoot%\System32\chcp.com %OLD_CP% >nul 2>&1
exit /b %CODE%
