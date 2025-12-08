@echo off
REM Grain Growth Run Script for Windows
REM Builds (if needed) and runs grain growth simulation

echo 🌾 Grain Growth Simulation
echo ==========================

REM Check if already built
if not exist "build\Release\grain_growth.exe" (
    echo 📦 Building project ^(first run^)...
    call build.bat
    echo.
)

cd build\Release

REM Check if FFmpeg is available for video creation
where ffmpeg >nul 2>nul
if %errorlevel% equ 0 (
    echo 🎬 FFmpeg detected - video will be created automatically
) else (
    echo ⚠️  FFmpeg not found - only PPM frames will be generated
)

echo.
echo 🚀 Starting simulation...
echo    This may take a few minutes depending on your system
echo.

REM Run the simulation
grain_growth.exe

echo.
echo ✅ Simulation completed!
echo.
echo 📁 Generated files:

REM List generated files
if exist "grain_growth.mp4" (
    echo   📹 grain_growth.mp4 - Animation video
)

if exist "grain_statistics.csv" (
    echo   📊 grain_statistics.csv - Simulation data
)

if exist "frame_*.ppm" (
    echo   🖼️  frame_*.ppm - Individual animation frames
)

if exist "grain_plot.ppm" (
    echo   📈 grain_plot.ppm - Statistics plot
)

echo.
echo 💡 Next steps:
if exist "grain_growth.mp4" (
    echo    - Play the video: start grain_growth.mp4
)
if exist "grain_statistics.csv" (
    echo    - Analyze data: start grain_statistics.csv
)
if exist "grain_plot.ppm" (
    echo    - View plot: start grain_plot.ppm
)

echo.
echo 🧹 To clean up generated files:
echo    clean.bat

REM Offer to create statistics plot
if exist "grain_statistics.csv" if exist "plot_csv.exe" (
    echo.
    set /p create_plot="📈 Create statistics plot? (y/N): "
    if /i "%create_plot%"=="y" (
        echo Creating plot...
        plot_csv.exe grain_statistics.csv grain_plot.ppm
        echo ✅ Plot saved as grain_plot.ppm
    )
)

pause