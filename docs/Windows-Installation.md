# Windows Installation Guide

## Quick Start (Easiest)

1. Download the latest release from GitHub
2. Extract the ZIP file to a folder
3. Double-click `run.bat`
4. Wait for the simulation to complete
5. Open `grain_growth.mp4` to see the animation

## Manual Installation

### Prerequisites

**Required:**
- **MinGW-w64** (C compiler for Windows)
- **CMake** (Build system)

**Optional (for video creation):**
- **FFmpeg** (Video processing)

### Step 1: Install MinGW-w64

1. Go to https://www.mingw-w64.org/downloads/
2. Download the latest MinGW-w64 installer
3. Run the installer with these settings:
   - Architecture: x86_64
   - Threads: posix
   - Exception: seh
   - Build revision: latest
4. Add to system PATH: `C:\mingw64\bin`

### Step 2: Install CMake

1. Go to https://cmake.org/download/
2. Download Windows x64 Installer
3. Run the installer
4. Add to system PATH during installation

### Step 3: Install FFmpeg (Optional)

1. Go to https://ffmpeg.org/download.html
2. Download Windows build
3. Extract and add `ffmpeg.exe` to PATH or project folder

### Step 4: Build and Run

1. Open Command Prompt or PowerShell
2. Navigate to the project folder
3. Run: `build.bat`
4. Run: `run.bat`

## Troubleshooting

### "gcc is not recognized"
- MinGW-w64 is not in your PATH
- Restart Command Prompt after adding to PATH
- Verify installation: `gcc --version`

### "cmake is not recognized"
- CMake is not in your PATH
- Restart Command Prompt after adding to PATH
- Verify installation: `cmake --version`

### Build fails
- Run as Administrator
- Ensure you have write permissions
- Check that you're using 64-bit tools

### No video created
- Install FFmpeg and add to PATH
- Or place `ffmpeg.exe` in the project folder
- Check that FFmpeg works: `ffmpeg --version`

## Alternative: WSL

If you have Windows 10/11, you can use WSL:

1. Install WSL: `wsl --install`
2. Open WSL terminal
3. Follow Linux instructions

## Performance Tips

- Close other applications while running
- Use SSD storage for faster I/O
- Ensure adequate RAM (2GB+ recommended)
- For large simulations, consider reducing parameters in code