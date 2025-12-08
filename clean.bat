@echo off
REM Grain Growth Clean Script for Windows
REM Removes generated files and build artifacts

echo 🧹 Cleaning Grain Growth Simulation...
echo =====================================

REM Remove build directory
if exist build (
    echo 🗑️  Removing build directory...
    rmdir /s /q build
)

REM Remove generated files in current directory
echo 🗑️  Removing generated files...

if exist "grain_growth.mp4" (
    del /f "grain_growth.mp4"
    echo    Removed: grain_growth.mp4
)

if exist "grain_statistics.csv" (
    del /f "grain_statistics.csv"
    echo    Removed: grain_statistics.csv
)

if exist "grain_plot.ppm" (
    del /f "grain_plot.ppm"
    echo    Removed: grain_plot.ppm
)

if exist "frame_*.ppm" (
    del /f "frame_*.ppm"
    echo    Removed: frame_*.ppm
)

echo.
echo ✅ Cleanup completed!
echo.
echo 📁 Project is now clean. To run again:
echo    run.bat