# Grain Growth Simulation - C Port

This is a C implementation of the grain growth simulation originally written in MATLAB. The simulation models the growth of crystalline grains in materials science using vertex-based polygonal representation.

## Features

- **Vertex-based grain growth**: Each grain is represented as a polygon with vertices that grow independently
- **Collision detection**: Prevents grain overlap using point-in-polygon collision detection
- **PPM image output**: Generates binary PPM images every 10 timesteps
- **MP4 video creation**: Automatically creates an MP4 animation using ffmpeg
- **Real-time progress tracking**: Shows simulation time and active grain count

## Parameters

- `NUM_NUCLEI`: Number of initial grains (15)
- `DOMAIN_SIZE`: Simulation domain size (20.0 units)
- `MAX_TIME`: Maximum simulation time (100.0)
- `DT`: Time step (0.1)
- `NUM_VERTICES`: Vertices per grain (40)
- `IMAGE_WIDTH/HEIGHT`: Output image resolution (800x800)
- `FRAME_INTERVAL`: Timesteps between frames (10)

## Compilation and Usage

### Prerequisites

- GCC compiler
- FFmpeg (for video creation)

### Build

```bash
make all
```

### Run Simulation

```bash
make run
```

### Clean Generated Files

```bash
make clean
```

### Check Dependencies

```bash
make install-deps
```

### Plot Statistics

```bash
make plot
```

Or manually:

```bash
./plot_csv grain_statistics.csv grain_plot.ppm
```

## Algorithm

1. **Initialization**: Creates random nuclei with polygonal vertices
2. **Growth**: Each vertex grows radially outward from its grain center
3. **Collision Detection**: Uses ray-casting algorithm to detect when vertices enter other grains
4. **Vertex Deactivation**: Stops individual vertex growth upon collision
5. **Grain Deactivation**: Deactivates entire grain when all vertices stop growing
6. **Visualization**: Generates PPM frames and converts to MP4

## Output

- `grain_growth.mp4`: Animation of the grain growth process
- `grain_statistics.csv`: Time-series data of grain statistics
- `grain_plot.ppm`: Plot of grain statistics over time
- Console output showing simulation progress and statistics

## File Structure

- `grain_growth.c`: Main simulation code
- `plot_csv.c`: CSV plotting utility
- `CMakeLists.txt`: CMake build configuration
- `Makefile`: Legacy build configuration
- `grain_growth`: Compiled simulation executable
- `plot_csv`: Compiled plotting executable
- `grain_growth.mp4`: Generated animation
- `grain_plot.ppm`: Generated statistics plot

## Technical Details

- Uses binary PPM format for efficient image writing
- Bresenham's line algorithm for polygon edge drawing
- Point-in-polygon test using ray casting
- FFmpeg integration for video compression
- Memory-efficient pixel buffer management
- Custom PPM-based plotting system for statistics visualization
- Simple bitmap font rendering for plot labels

## Comparison with MATLAB Version

The C version provides:
- Faster execution speed
- Direct binary image output
- Automated video creation
- Lower memory footprint
- Better performance for large simulations