# Grain Growth Simulation - Windows Version

## 🚀 Quick Start

1. **Download** the latest release from GitHub
2. **Extract** the ZIP file to any folder
3. **Double-click** `run.bat` to start the simulation
4. **Wait** for the simulation to complete
5. **Open** `grain_growth.mp4` to see the animation

That's it! No installation required.

## 📋 System Requirements

- **Windows 10 or later** (64-bit)
- **2GB+ RAM** recommended
- **100MB+ free disk space**

## 🎬 Optional: Video Creation

For automatic video creation, install FFmpeg:
1. Download from: https://ffmpeg.org/download.html
2. Add `ffmpeg.exe` to the same folder as the simulation
3. Or install FFmpeg system-wide and add to PATH

## 🎮 Usage

### One-Click Run
```cmd
run.bat
```

### Manual Control
```cmd
# Build (if you have source code)
build.bat

# Run simulation
cd build\Release
grain_growth.exe

# Create statistics plot
plot_csv.exe grain_statistics.csv grain_plot.ppm

# Clean up
clean.bat
```

## 📁 Output Files

After running, you'll find:
- **`grain_growth.mp4`** - Animation video
- **`grain_statistics.csv`** - Simulation data
- **`frame_*.ppm`** - Individual frames (if video creation fails)
- **`grain_plot.ppm`** - Statistics plot (optional)

## 🛠️ Troubleshooting

### "Application cannot be opened"
- Windows Defender may block the executable
- Right-click → Properties → Unblock
- Or run as Administrator

### "FFmpeg not found"
- Video creation will be skipped
- Simulation still works and creates PPM frames
- Install FFmpeg to enable automatic video creation

### "Out of memory"
- Close other applications
- Ensure you have sufficient RAM
- Try reducing simulation parameters in source code

### Simulation is slow
- This is normal for complex simulations
- Consider reducing `NUM_NUCLEI` or `MAX_TIME`
- Use SSD storage for better performance

## 📚 Advanced Usage

### Customization
Edit `grain_growth.c` to modify:
- `NUM_NUCLEI`: Number of grains (default: 50)
- `DOMAIN_SIZE`: Simulation area (default: 20.0)
- `MAX_TIME`: Maximum simulation time (default: 40.0)
- `NUM_VERTICES`: Vertices per grain (default: 60)

### Command Line Options
The simulation accepts these parameters:
- No command line options currently supported
- All configuration is done through source code constants

## 🔧 Technical Details

- **Compiler**: MinGW-w64 with GCC
- **Build System**: CMake
- **Graphics**: Binary PPM format
- **Video**: H.264/MP4 (via FFmpeg)
- **Math**: Standard C math library

## 📞 Support

If you encounter issues:
1. Check this troubleshooting section
2. Try running as Administrator
3. Ensure Windows and graphics drivers are updated
4. Report issues on GitHub repository

## 📄 License

This project is open source. See LICENSE file for details.