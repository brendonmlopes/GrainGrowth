@echo off
REM Grain Growth Build Script for Windows
REM Builds the grain growth simulation on Windows

echo 🌾 Grain Growth Simulation Builder
echo ================================

REM Check if GCC is available
where gcc >nul 2>nul
if %errorlevel% neq 0 (
    echo ❌ GCC not found. Please install MinGW-w64:
    echo    1. Download from: https://www.mingw-w64.org/downloads/
    echo    2. Or use MSYS2: https://www.msys2.org/
    echo    3. Add to PATH after installation
    pause
    exit /b 1
)

echo ✅ GCC found

REM Check if CMake is available
where cmake >nul 2>nul
if %errorlevel% neq 0 (
    echo ❌ CMake not found. Please install CMake:
    echo    1. Download from: https://cmake.org/download/
    echo    2. Add to PATH after installation
    pause
    exit /b 1
)

echo ✅ CMake found

REM Check if FFmpeg is available
where ffmpeg >nul 2>nul
if %errorlevel% neq 0 (
    echo ⚠️  FFmpeg not found. Video creation will not work.
    echo    To install FFmpeg: https://ffmpeg.org/download.html
) else (
    echo ✅ FFmpeg found
)

REM Create build directory
if exist build (
    echo 🗑️  Cleaning existing build directory...
    rmdir /s /q build
)

mkdir build
cd build

echo.
echo 🔨 Building the project...

REM Configure with CMake
cmake .. -DCMAKE_BUILD_TYPE=Release

REM Build
cmake --build . --config Release

echo.
echo ✅ Build completed successfully!
echo.
echo Executables created:
echo   - build\Release\grain_growth.exe (main simulation)
echo   - build\Release\plot_csv.exe (plotting utility)
echo.
echo To run the simulation:
echo   cd build\Release && grain_growth.exe
echo.
echo Or use the convenient run script:
echo   run.bat