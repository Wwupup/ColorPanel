# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

ColorPanel is a C++ desktop application that provides a color palette interface using ImGui. The main functionality includes:
- A main window with a "设置背景色" (Set Background Color) button
- A color picker dialog that opens when the button is clicked
- Real-time background color changes based on user selection
- Clean, modern ImGui interface with Chinese text support

## Build System

This project uses modern CMake (3.16+) with the following commands:

### Windows (Visual Studio)
```bash
# Using provided build script (includes install)
build.bat

# Manual build and install
mkdir build && cd build
cmake .. -G "Visual Studio 17 2022" -A x64
cmake --build . --config Release
cmake --install . --config Release
```

### Linux/macOS
```bash
# Using provided build script (includes install)
chmod +x build.sh && ./build.sh

# Manual build and install
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . -j$(nproc)
cmake --install . --config Release
```

### Output Locations
- **Build output**: `build/bin/ColorPanel.exe` (Windows) or `build/bin/ColorPanel` (Linux/macOS)
- **Install output**: `install/bin/ColorPanel.exe` (Windows) or `install/bin/ColorPanel` (Linux/macOS)
- **Dependencies**: Automatically copied to output directories

## Architecture

### Dependencies (external/)
- **GLFW 3.4**: Window management and OpenGL context creation
- **ImGui 1.92.2b**: Immediate mode GUI library with GLFW and OpenGL3 backends
- **GLAD**: OpenGL function loader
- **spdlog 1.15.3**: Modern logging library

### Source Structure
- `src/main.cpp`: Main application with ColorPanel class containing the UI logic
- `CMakeLists.txt`: Modern CMake configuration with proper target linking
- `build.bat/.sh`: Convenience build scripts for different platforms

### Key Components
- **ColorPanel class**: Manages UI state and rendering, contains background color state
- **GLFW integration**: Window creation, event handling, OpenGL context
- **ImGui rendering**: Main window and color picker dialog
- **OpenGL**: Background color rendering using selected color values

## Development Notes

### CMake Configuration
- Uses modern CMake practices with target-based linking
- Properly configures all external dependencies as subdirectories
- Sets C++17 standard with compiler-specific warnings
- Creates static libraries for GLAD and ImGui with proper include directories

### Code Structure
- Single main.cpp with embedded ColorPanel class
- Uses RAII patterns for resource management
- Proper error handling with spdlog for logging
- Clean separation between rendering and application logic

### Dependency Management
- All static libraries (GLAD, ImGui) are automatically linked
- Runtime dependencies are copied to output directory during build
- Install target includes all necessary libraries and dependencies
- Assets directory contents are copied to output during build

### Building New Features
When adding new functionality:
1. Modify the ColorPanel class in `src/main.cpp`
2. Add any new dependencies to `CMakeLists.txt` 
3. Update build scripts if necessary
4. Test on both Debug and Release configurations
5. Use `cmake --install` to create distributable package

## 使用习惯
1. 回答使用中文，代码注释使用英文，代码中输出的日志使用英文
2. 每次回答需要结构性思考，如果我没有直接让你写代码，你就需要先将架构文档写到/docs中
3. .cpp文件和.h文件都放置于/src下