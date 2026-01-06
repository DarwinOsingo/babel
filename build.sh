#!/bin/bash
# TextGen Build Script

set -e  # Exit on error

echo "Building TextGen..."
echo "===================="

# Create build directory
mkdir -p build
cd build

# Run CMake
echo "Generating build files with CMake..."
cmake ..

# Build
echo "Compiling..."
make -j$(nproc)

echo ""
echo "Build complete!"
echo "===================="
echo "Executable: ./textgen"
echo ""
echo "To install globally:"
echo "  sudo make install"
echo ""
echo "To run tests:"
echo "  make test"
echo ""
echo "To get help:"
echo "  ./textgen --help"
