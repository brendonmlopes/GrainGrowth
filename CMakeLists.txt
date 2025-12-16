cmake_minimum_required(VERSION 3.10)
project(GrainGrowth C)

# Set C standard
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Find OpenMP
find_package(OpenMP)
if(OpenMP_C_FOUND)
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${OpenMP_C_FLAGS}")
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} ${OpenMP_EXE_LINKER_FLAGS}")
endif()

# Compiler flags (equivalent to current Makefile)
if(CMAKE_COMPILER_IS_GNUCC)
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra")
    set(CMAKE_C_FLAGS_RELEASE "-O3 -march=native -mtune=native -flto -ffast-math -funroll-loops")
endif()

# Windows-specific flags
if(WIN32)
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -static-libgcc -static-libstdc++")
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static")
endif()

# Add executables
add_executable(grain_growth grain_growth.c)
add_executable(plot_csv plot_csv.c)

# Link math library
if(WIN32)
    # Windows doesn't need -lm for math functions
else()
    target_link_libraries(grain_growth PRIVATE m)
    target_link_libraries(plot_csv PRIVATE m)
endif()

# Link OpenMP if found
if(OpenMP_C_FOUND)
    target_link_libraries(grain_growth PRIVATE OpenMP::OpenMP_C)
endif()

# Set build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Custom targets for workflow
add_custom_target(run
    COMMAND grain_growth
    DEPENDS grain_growth
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    COMMENT "Running grain growth simulation"
)

add_custom_target(plot
    COMMAND plot_csv grain_statistics.csv grain_plot.ppm
    DEPENDS plot_csv
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    COMMENT "Creating CSV plot"
)

add_custom_target(clean-all
    COMMAND ${CMAKE_BUILD_TOOL} clean
    COMMAND ${CMAKE_COMMAND} -E remove -f frame_*.ppm grain_growth.mp4 grain_statistics.csv grain_plot.ppm
    COMMENT "Cleaning all generated files"
)

# Install target (optional)
install(TARGETS grain_growth plot_csv DESTINATION bin)

# Find FFmpeg (optional, for better integration)
find_program(FFMPEG_EXECUTABLE ffmpeg)
if(FFMPEG_EXECUTABLE)
    add_custom_target(video
        COMMAND ${FFMPEG_EXECUTABLE} -framerate 10 -i frame_%04d.ppm -c:v libx264 -pix_fmt yuv420p grain_growth.mp4 -y
        COMMAND ${CMAKE_COMMAND} -E remove -f frame_*.ppm
        DEPENDS grain_growth
        WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
        COMMENT "Creating MP4 video from frames"
    )
endif()