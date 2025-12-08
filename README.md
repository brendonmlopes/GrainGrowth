# Grain Growth Simulation

A C implementation of grain growth simulation that models crystalline grain formation using vertex-based polygonal representation. Perfect for materials science visualization and research.

## 🚀 Quick Start

```bash
git clone <repository-url>
cd GrainGrowth
./run.sh
```

That's it! The simulation will automatically build and run, creating `grain_growth.mp4` with the animation.

## ✨ Features

- **Vertex-based grain growth**: Each grain grows as a polygon with independently moving vertices
- **Advanced collision detection**: Prevents grain overlap using point-in-polygon algorithms
- **Ghosting prevention**: Enhanced collision detection in end scenarios to prevent unrealistic growth
- **Automatic video creation**: Generates MP4 animation using FFmpeg
- **Real-time progress tracking**: Shows simulation time and active grain count
- **Statistical analysis**: Outputs grain size statistics over time

## 📋 Requirements

### Required
- **GCC compiler** (for building the C code)
- **CMake** (for build management)

### Optional (but recommended)
- **FFmpeg** (for automatic video creation)

## 🛠️ Installation

### Linux (Ubuntu/Debian)
```bash
sudo apt update
sudo apt install build-essential cmake ffmpeg
```

### Linux (CentOS/RHEL/Fedora)
```bash
# CentOS/RHEL
sudo yum groupinstall "Development Tools"
sudo yum install cmake ffmpeg

# Fedora
sudo dnf groupinstall "Development Tools"
sudo dnf install cmake ffmpeg
```

# Install dependencies
brew install cmake ffmpeg
```

### Windows

#### Option 1: Pre-compiled Executables (Recommended)
1. Download the latest release from GitHub
2. Extract to a folder
3. Double-click `run.bat`

#### Option 2: Compile from Source
1. Install **MinGW-w64** (https://www.mingw-w64.org/downloads/)
2. Install **CMake** (https://cmake.org/download/)
3. Add both to system PATH
4. Double-click `build.bat` to compile
5. Run `run.bat` to start simulation

#### Option 3: WSL (Advanced)
1. Install **WSL** (Windows Subsystem for Linux)
2. Follow Linux instructions in WSL environment

## 🎮 Usage

### One-Click Run (Recommended)

**Linux:**
```bash
./run.sh
```

**Windows:**
```cmd
run.bat
```

This will:
- Automatically build the project if needed
- Run the simulation
- Create the video (if FFmpeg is available)
- Show you where to find the results

### Manual Control

**Linux:**
```bash
# Build only
./build.sh

# Run simulation (must be in build directory)
cd build && ./grain_growth

# Clean everything
./clean.sh
```

**Windows:**
```cmd
# Build only
build.bat

# Run simulation (must be in build\Release directory)
cd build\Release && grain_growth.exe

# Clean everything
clean.bat
```

### Customization
You can modify simulation parameters by editing `grain_growth.c`:
- `NUM_NUCLEI`: Number of initial grains
- `DOMAIN_SIZE`: Simulation domain size
- `MAX_TIME`: Maximum simulation time
- `NUM_VERTICES`: Vertices per grain

## 📊 Output Files

After running, you'll find:

- **`grain_growth.mp4`** - Animation of the grain growth process
- **`grain_statistics.csv`** - Time-series data of grain statistics
- **`frame_*.ppm`** - Individual animation frames (if video creation fails)
- **`grain_plot.ppm`** - Statistics plot (optional)

## 🔧 Algorithm Overview

1. **Initialization**: Creates random nuclei with polygonal vertices
2. **Growth Phase**: Each vertex grows radially outward from its grain center
3. **Collision Detection**: Uses ray-casting to detect when vertices enter other grains
4. **Enhanced End-Scenario**: When >90% of vertices are dead, checks distances to prevent ghosting
5. **Vertex Deactivation**: Stops individual vertex growth upon collision
6. **Grain Deactivation**: Deactivates entire grain when all vertices stop growing
7. **Visualization**: Generates frames and converts to MP4

## 📁 File Structure

```
GrainGrowth/
├── README.md              # This file
├── grain_growth.c         # Main simulation code
├── plot_csv.c            # CSV plotting utility
├── CMakeLists.txt        # CMake build configuration
├── build.sh              # Linux build script
├── run.sh                # Linux run script
├── clean.sh              # Linux cleanup script
├── build.bat             # Windows build script
├── run.bat              # Windows run script
├── clean.bat            # Windows cleanup script
├── build-windows.sh      # Cross-compilation script
├── cmake/               # CMake toolchain files
│   └── mingw-w64-x86_64.cmake
├── dist/                # Distribution directory
│   └── windows/         # Windows binaries
└── build/               # Build directory (created automatically)
    ├── grain_growth      # Linux compiled simulation
    ├── plot_csv          # Linux compiled plotting utility
    └── *.ppm, *.mp4      # Generated output files
```

## 🐛 Troubleshooting

### Build Issues

**"GCC not found"**
- Install GCC using the commands in the Installation section
- On Windows: Install MinGW-w64 from https://www.mingw-w64.org/downloads/

**"CMake not found"**
- Install CMake using your system package manager
- Or download from https://cmake.org/download/

**Build fails with errors**
- Run cleanup script first (`./clean.sh` or `clean.bat`)
- Ensure you have at least 1GB of free disk space
- Try running build script manually to see detailed error messages

**Windows-specific issues**
- Ensure MinGW-w64 and CMake are in your system PATH
- Run Command Prompt as Administrator if needed
- Check that you're using 64-bit versions of tools

### Runtime Issues

**"FFmpeg not found"**
- Simulation will still run, but only PPM frames will be created
- Install FFmpeg to get automatic video creation
- You can manually create video from frames using any video editor

**Simulation runs slowly**
- This is normal for complex simulations
- Try reducing `NUM_NUCLEI` or `MAX_TIME` in the code
- Close other applications to free up CPU resources

**No output files created**
- Check that you have write permissions in the directory
- Ensure the simulation completed without errors
- Look for error messages in the console output

### Video Issues

**Video is corrupted or won't play**
- Try installing VLC Media Player (plays almost anything)
- Check if FFmpeg completed successfully
- Individual frames are saved as `frame_*.ppm` files

**Video creation fails**
- Install FFmpeg using the commands in Installation section
- Manually create video: `ffmpeg -framerate 10 -i frame_%04d.ppm -c:v libx264 -pix_fmt yuv420p grain_growth.mp4`

## 🔬 Technical Details

- **Collision Detection**: Point-in-polygon test using ray casting algorithm
- **Ghosting Prevention**: Enhanced collision detection when >90% vertices are dead
- **Graphics**: Binary PPM format with Bresenham's line algorithm
- **Performance**: Optimized with spatial grid for efficient neighbor searching
- **Memory**: Efficient pixel buffer management for large simulations
- **Math**: Uses standard C math library for geometric calculations

## 📈 Performance

The C implementation provides significant advantages over interpreted versions:
- **10-100x faster** execution speed
- **Lower memory footprint** through efficient data structures
- **Better scalability** for large simulations
- **Direct hardware access** for optimized calculations

## 🤝 Contributing

Feel free to:
- Report bugs or issues
- Suggest improvements
- Submit pull requests
- Share interesting simulation results

## 📄 License

This project is open source. See LICENSE file for details.

## 📚 References

This simulation implements standard grain growth algorithms used in materials science research. For more information, see:
- "Grain Growth in Polycrystalline Materials" - Materials Science literature
- "Vertex Models for Grain Growth" - Computational materials science papers
