#!/bin/bash

echo "Building ColorPanel..."

# 创建构建目录
if [ ! -d "build" ]; then
    mkdir build
fi

cd build

# 配置CMake
cmake .. -DCMAKE_BUILD_TYPE=Release
if [ $? -ne 0 ]; then
    echo "CMake configuration failed!"
    exit 1
fi

# Build project
cmake --build . --config Release -j$(nproc)
if [ $? -ne 0 ]; then
    echo "Build failed!"
    exit 1
fi

echo ""
echo "Installing to install directory..."
cmake --install . --config Release
if [ $? -ne 0 ]; then
    echo "Install failed!"
    exit 1
fi

echo ""
echo "Build and install completed successfully!"
echo "Executable location: build/bin/ColorPanel"
echo "Install location: install/bin/ColorPanel"