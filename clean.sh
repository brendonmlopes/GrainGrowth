#!/bin/bash

# Grain Growth Clean Script
# Removes generated files and build artifacts

echo "🧹 Cleaning Grain Growth Simulation..."
echo "====================================="

# Remove build directory
if [ -d "build" ]; then
    echo "🗑️  Removing build directory..."
    rm -rf build
fi

# Remove generated files in current directory
echo "🗑️  Removing generated files..."

files_to_remove=(
    "grain_growth.mp4"
    "grain_statistics.csv" 
    "grain_plot.ppm"
    "frame_*.ppm"
)

for pattern in "${files_to_remove[@]}"; do
    if ls $pattern 1> /dev/null 2>&1; then
        rm -f $pattern
        echo "   Removed: $pattern"
    fi
done

echo ""
echo "✅ Cleanup completed!"
echo ""
echo "📁 Project is now clean. To run again:"
echo "   ./run.sh"