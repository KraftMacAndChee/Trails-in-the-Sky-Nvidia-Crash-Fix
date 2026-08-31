@echo off
setlocal

set "SILENT_DIR=%~dp0"
set "VCVARS=C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
if not exist "%VCVARS%" set "VCVARS=C:\Program Files (x86)\Microsoft Visual Studio\2017\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
if not exist "%VCVARS%" (
    echo Visual Studio x64 build tools were not found.
    exit /b 1
)

if not exist "%SILENT_DIR%build" mkdir "%SILENT_DIR%build"
call "%VCVARS%" >nul
if errorlevel 1 exit /b 1

cl.exe /nologo /c /O2 /GS- /GR- /EHs-c- /Zl /std:c++14 /W4 /WX ^
    /Fo:"%SILENT_DIR%build\d3d11_silent.obj" ^
    "%SILENT_DIR%d3d11_silent.cpp"
if errorlevel 1 exit /b 1

link.exe /nologo /DLL /NODEFAULTLIB /ENTRY:DllMain /OPT:REF /OPT:ICF ^
    /DEF:"%SILENT_DIR%d3d11.def" ^
    /OUT:"%SILENT_DIR%build\d3d11.dll" ^
    /IMPLIB:"%SILENT_DIR%build\d3d11_silent.lib" ^
    "%SILENT_DIR%build\d3d11_silent.obj" kernel32.lib
if errorlevel 1 exit /b 1

cl.exe /nologo /O2 /MT /EHsc /GR- /std:c++14 /W4 /WX ^
    /Fo:"%SILENT_DIR%build\smoke_test.obj" ^
    "%SILENT_DIR%smoke_test.cpp" ^
    /link /OUT:"%SILENT_DIR%build\smoke_test.exe"

exit /b %errorlevel%
