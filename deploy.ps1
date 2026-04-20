
$scriptPath = Split-Path -Parent $MyInvocation.MyCommand.Path
$deployDir = Join-Path $scriptPath "deploy"
$exePath = Join-Path $scriptPath "build\Release\GaussianFilterDemo.exe"
$anacondaBin = "D:\Anaconda3\Library\bin"
$anacondaPlugins = "D:\Anaconda3\Library\plugins"

Write-Host "========================================"
Write-Host "GaussianFilterDemo Deployment Script"
Write-Host "========================================"
Write-Host ""

if (-not (Test-Path $deployDir)) {
    Write-Host "[1/5] Creating deployment directory..."
    New-Item -ItemType Directory -Force -Path $deployDir | Out-Null
}

if (-not (Test-Path $exePath)) {
    Write-Host "ERROR: Executable not found at: $exePath"
    Write-Host "Please build the project first."
    Read-Host "Press Enter to exit"
    exit 1
}

Write-Host "[2/5] Copying executable..."
Copy-Item $exePath $deployDir -Force

$qtDlls = @(
    "Qt5Core.dll",
    "Qt5Gui.dll",
    "Qt5Widgets.dll"
)

Write-Host "[3/5] Copying Qt DLLs..."
foreach ($dll in $qtDlls) {
    $src = Join-Path $anacondaBin $dll
    if (Test-Path $src) {
        Copy-Item $src $deployDir -Force
        Write-Host "  Copied: $dll"
    } else {
        Write-Host "  WARNING: $dll not found!"
    }
}

$opencvDlls = @(
    "opencv_core401.dll",
    "opencv_imgproc401.dll",
    "opencv_imgcodecs401.dll",
    "opencv_highgui401.dll",
    "opencv_videoio401.dll",
    "opencv_photo401.dll",
    "opencv_ffmpeg401_64.dll"
)

Write-Host "[4/5] Copying OpenCV DLLs..."
foreach ($dll in $opencvDlls) {
    $src = Join-Path $anacondaBin $dll
    if (Test-Path $src) {
        Copy-Item $src $deployDir -Force
        Write-Host "  Copied: $dll"
    } else {
        Write-Host "  Skipped: $dll (not required)"
    }
}

$platformsDir = Join-Path $deployDir "platforms"
if (-not (Test-Path $platformsDir)) {
    New-Item -ItemType Directory -Force -Path $platformsDir | Out-Null
}

Write-Host "[5/5] Copying Qt platform plugin..."
$qwindowsSrc = Join-Path $anacondaPlugins "platforms\qwindows.dll"
if (Test-Path $qwindowsSrc) {
    Copy-Item $qwindowsSrc $platformsDir -Force
    Write-Host "  Copied: platforms\qwindows.dll"
} else {
    Write-Host "  WARNING: qwindows.dll not found!"
}

Write-Host ""
Write-Host "========================================"
Write-Host "Deployment Complete!"
Write-Host "========================================"
Write-Host ""
Write-Host "Files in deploy directory:"
Get-ChildItem $deployDir -Recurse | Select-Object Name, FullName
Write-Host ""
Write-Host "You can now run: $deployDir\GaussianFilterDemo.exe"
Write-Host ""
Read-Host "Press Enter to exit"
