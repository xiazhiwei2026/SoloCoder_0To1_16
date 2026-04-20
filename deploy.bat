@echo off
echo ========================================
echo GaussianFilterDemo Deployment Script
echo ========================================
echo.

set "SCRIPT_DIR=%~dp0"
set "EXE_PATH=%SCRIPT_DIR%build\Release\GaussianFilterDemo.exe"
set "DEPLOY_DIR=%SCRIPT_DIR%deploy"

echo [1/4] Creating deployment directory...
if not exist "%DEPLOY_DIR%" mkdir "%DEPLOY_DIR%"

echo [2/4] Copying executable...
if exist "%EXE_PATH%" (
    copy /Y "%EXE_PATH%" "%DEPLOY_DIR%\"
) else (
    echo ERROR: Executable not found at %EXE_PATH%
    echo Please build the project first using:
    echo   cd build
    echo   cmake --build . --config Release
    pause
    exit /b 1
)

echo [3/4] Looking for Qt deployment tool (windeployqt)...
set "WINDEPLOYQT="

:: Search common Qt locations
for %%p in (
    "D:\Anaconda3\Library\bin\windeployqt.exe"
    "C:\Qt\*\*\bin\windeployqt.exe"
    "D:\Qt\*\*\bin\windeployqt.exe"
) do (
    if exist %%p (
        set "WINDEPLOYQT=%%p"
        goto :found_qt
    )
)

:: Try to find windeployqt in PATH
where windeployqt >nul 2>&1
if %errorlevel% equ 0 (
    set "WINDEPLOYQT=windeployqt"
    goto :found_qt
)

:found_qt
if defined WINDEPLOYQT (
    echo [4/4] Running windeployqt to deploy Qt libraries...
    echo Using: %WINDEPLOYQT%
    "%WINDEPLOYQT%" --release --no-compiler-runtime "%DEPLOY_DIR%\GaussianFilterDemo.exe"
) else (
    echo.
    echo WARNING: windeployqt not found automatically.
    echo.
    echo ========================================
    echo MANUAL DEPLOYMENT REQUIRED
    echo ========================================
    echo.
    echo You need to copy the following DLLs to the 'deploy' folder:
    echo.
    echo FROM: D:\Anaconda3\Library\bin\
    echo   - Qt5Core.dll
    echo   - Qt5Gui.dll
    echo   - Qt5Widgets.dll
    echo   - opencv_core401.dll
    echo   - opencv_imgproc401.dll
    echo   - opencv_imgcodecs401.dll
    echo   - opencv_highgui401.dll
    echo   - (and any other opencv_*.dll files)
    echo.
    echo ALSO create this folder structure:
    echo   deploy\platforms\
    echo     and copy: qwindows.dll
    echo     FROM: D:\Anaconda3\Library\plugins\platforms\
    echo.
)

echo.
echo ========================================
echo Deployment complete!
echo ========================================
echo.
echo The executable is in: %DEPLOY_DIR%
echo.
echo To run the program:
echo   1. Make sure all required DLLs are in the same folder as the exe
echo   2. Double-click: GaussianFilterDemo.exe
echo.
pause
