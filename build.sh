#!/bin/bash

# Grain Growth Build Script
# Automatically builds the grain growth simulation

set -e

echo "🌾 Grain Growth Simulation Builder"
echo "=================================="

# Detect OS
if [[ "$OSTYPE" == "linux-gnu"* ]]; then
    OS="Linux"
elif [[ "$OSTYPE" == "darwin"* ]]; then
    OS="macOS"
elif [[ "$OSTYPE" == "msys" ]] || [[ "$OSTYPE" == "cygwin" ]]; then
    OS="Windows"
else
    OS="Unknown"
fi

echo "Detected OS: $OS"

# Check dependencies
echo ""
echo "🔍 Checking dependencies..."

# Check GCC
if ! command -v gcc &> /dev/null; then
    echo "❌ GCC not found. Please install GCC:"
    case $OS in
        "Linux")
            echo "   Ubuntu/Debian: sudo apt install build-essential"
            echo "   CentOS/RHEL: sudo yum groupinstall 'Development Tools'"
            echo "   Fedora: sudo dnf groupinstall 'Development Tools'"
            ;;
        "macOS")
            echo "   Install Xcode Command Line Tools: xcode-select --install"
            ;;
        "Windows")
            echo "   Install MinGW-w64 or use WSL"
            ;;
    esac
    exit 1
else
    echo "✅ GCC found: $(gcc --version | head -n1)"
fi

# Check CMake
if ! command -v cmake &> /dev/null; then
    echo "❌ CMake not found. Please install CMake:"
    case $OS in
        "Linux")
            echo "   Ubuntu/Debian: sudo apt install cmake"
            echo "   CentOS/RHEL: sudo yum install cmake"
            echo "   Fedora: sudo dnf install cmake"
            ;;
        "macOS")
            echo "   brew install cmake"
            ;;
        "Windows")
            echo "   Download from https://cmake.org/download/"
            ;;
    esac
    exit 1
else
    echo "✅ CMake found: $(cmake --version | head -n1)"
fi

# Check FFmpeg (optional but recommended)
if ! command -v ffmpeg &> /dev/null; then
    echo "⚠️  FFmpeg not found. Video creation will not work."
    echo "   To install FFmpeg:"
    case $OS in
        "Linux")
            echo "   Ubuntu/Debian: sudo apt install ffmpeg"
            echo "   CentOS/RHEL: sudo yum install ffmpeg"
            echo "   Fedora: sudo dnf install ffmpeg"
            ;;
        "macOS")
            echo "   brew install ffmpeg"
            ;;
        "Windows")
            echo "   Download from https://ffmpeg.org/download.html"
            ;;
    esac
else
    echo "✅ FFmpeg found: $(ffmpeg -version | head -n1)"
fi

# Build the project
echo ""
echo "🔨 Building the project..."

# Create build directory
if [ -d "build" ]; then
    echo "Cleaning existing build directory..."
    rm -rf build
fi

mkdir build
cd build

# Configure with CMake
echo "Configuring with CMake..."
cmake .. -DCMAKE_BUILD_TYPE=Release

# Build
echo "Compiling..."
cmake --build . --config Release

echo ""
echo "✅ Build completed successfully!"
echo ""
echo "Executables created:"
echo "  - build/grain_growth (main simulation)"
echo "  - build/plot_csv (plotting utility)"
echo ""
echo "To run the simulation:"
echo "  cd build && ./grain_growth"
echo ""
echo "Or use the convenient run script:"
echo "  ./run.sh"