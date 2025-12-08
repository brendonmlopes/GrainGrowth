#!/bin/bash

# Grain Growth Run Script
# Builds (if needed) and runs the grain growth simulation

set -e

echo "🌾 Grain Growth Simulation"
echo "=========================="

# Check if already built
if [ ! -f "build/grain_growth" ]; then
    echo "📦 Building the project (first run)..."
    ./build.sh
    echo ""
fi

cd build

# Check if FFmpeg is available for video creation
if command -v ffmpeg &> /dev/null; then
    FFMPEG_AVAILABLE=true
    echo "🎬 FFmpeg detected - video will be created automatically"
else
    FFMPEG_AVAILABLE=false
    echo "⚠️  FFmpeg not found - only PPM frames will be generated"
fi

echo ""
echo "🚀 Starting simulation..."
echo "   This may take a few minutes depending on your system"
echo ""

# Run the simulation
./grain_growth

echo ""
echo "✅ Simulation completed!"
echo ""
echo "📁 Generated files:"

# List generated files
if [ -f "grain_growth.mp4" ]; then
    echo "  📹 grain_growth.mp4 - Animation video"
fi

if [ -f "grain_statistics.csv" ]; then
    echo "  📊 grain_statistics.csv - Simulation data"
fi

if ls frame_*.ppm 1> /dev/null 2>&1; then
    echo "  🖼️  frame_*.ppm - Individual animation frames"
fi

if [ -f "grain_plot.ppm" ]; then
    echo "  📈 grain_plot.ppm - Statistics plot"
fi

echo ""
echo "💡 Next steps:"
if [ -f "grain_growth.mp4" ]; then
    echo "   - Play the video: open grain_growth.mp4"
fi
if [ -f "grain_statistics.csv" ]; then
    echo "   - Analyze data: open grain_statistics.csv"
fi
if [ -f "grain_plot.ppm" ]; then
    echo "   - View plot: open grain_plot.ppm"
fi

echo ""
echo "🧹 To clean up generated files:"
echo "   ./clean.sh"

# Offer to create statistics plot
if [ -f "grain_statistics.csv" ] && [ -f "plot_csv" ]; then
    echo ""
    read -p "📈 Create statistics plot? (y/N): " -n 1 -r
    echo
    if [[ $REPLY =~ ^[Yy]$ ]]; then
        echo "Creating plot..."
        ./plot_csv grain_statistics.csv grain_plot.ppm
        echo "✅ Plot saved as grain_plot.ppm"
    fi
fi