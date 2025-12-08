#!/bin/bash

# Grain Growth Windows Build Script
# Cross-compiles for Windows using MinGW-w64

set -e

echo "🌾 Grain Growth Windows Builder"
echo "=============================="

# Check for MinGW-w64 cross-compiler
if ! command -v x86_64-w64-mingw32-gcc &> /dev/null; then
    echo "❌ MinGW-w64 cross-compiler not found."
    echo ""
    echo "To install on Ubuntu/Debian:"
    echo "  sudo apt install mingw-w64"
    echo ""
    echo "To install on CentOS/RHEL/Fedora:"
    echo "  sudo yum install mingw64-gcc"
    echo "  sudo dnf install mingw64-gcc"
    echo ""
    echo "On other systems, please install MinGW-w64 manually."
    exit 1
fi

echo "✅ MinGW-w64 found: $(x86_64-w64-mingw32-gcc --version | head -n1)"

# Create Windows build directory
if [ -d "build-windows" ]; then
    echo "Cleaning existing Windows build directory..."
    rm -rf build-windows
fi

mkdir build-windows
cd build-windows

echo ""
echo "🔨 Configuring for Windows..."

# Configure CMake for Windows cross-compilation
cmake .. -DCMAKE_TOOLCHAIN_FILE=../cmake/mingw-w64-x86_64.cmake \
         -DCMAKE_BUILD_TYPE=Release \
         -DCMAKE_INSTALL_PREFIX=../dist/windows

echo ""
echo "🔨 Building Windows executables..."

# Build
cmake --build . --config Release

echo ""
echo "✅ Windows build completed!"
echo ""
echo "Windows executables created:"
echo "  - build-windows/grain_growth.exe"
echo "  - build-windows/plot_csv.exe"
echo ""
echo "To copy to distribution directory:"
echo "  cp *.exe ../dist/windows/"