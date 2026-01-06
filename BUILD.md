# TextGen Build & Installation Guide

## System Requirements

- **Compiler**: C++17 compatible (GCC 7+, Clang 5+, MSVC 2017+)
- **Build Tool**: CMake 3.10+ (optional, or use g++ directly)
- **Platform**: Linux, macOS, Windows (WSL)
- **Dependencies**: None! (Only C++ Standard Library)

## Quick Build

### Option 1: Using g++ (Simplest)

```bash
# Navigate to project directory
cd /home/darwin/postmo/babel

# Compile
g++ -std=c++17 -O3 -Wall -Wextra -pthread -o textgen src/*.cpp -I./include

# Run
./textgen --help
```

### Option 2: Using CMake

```bash
cd /home/darwin/postmo/babel
mkdir -p build
cd build
cmake ..
make
./textgen --help
```

### Option 3: Using provided build script

```bash
cd /home/darwin/postmo/babel
chmod +x build.sh
./build.sh
cd build
./textgen --help
```

## Compiler Flags Explained

- `-std=c++17`: Use C++17 standard (required for features like structured bindings)
- `-O3`: Maximum optimization for best performance
- `-Wall -Wextra`: Enable all warnings for code quality
- `-pthread`: Link threading library
- `-g`: Add debug symbols (optional, omit for smaller binary)
- `-DNDEBUG`: Disable assertions (use in release builds)

## Build Variants

### Debug Build (with debugging symbols)

```bash
g++ -std=c++17 -g -Wall -Wextra -pthread -o textgen_debug src/*.cpp -I./include
gdb ./textgen_debug
```

### Release Build (optimized, no debug info)

```bash
g++ -std=c++17 -O3 -DNDEBUG -Wall -Wextra -pthread -o textgen src/*.cpp -I./include
strip textgen  # Remove symbols for smaller binary
ls -lh textgen
```

### Static Build (no dependencies needed at runtime)

```bash
g++ -std=c++17 -O3 -Wall -Wextra -pthread -static -o textgen src/*.cpp -I./include
```

## Compiler Support

### GCC

```bash
# Check GCC version
g++ --version

# Build
g++ -std=c++17 -O3 -pthread -o textgen src/*.cpp -I./include
```

### Clang

```bash
# Check Clang version
clang++ --version

# Build
clang++ -std=c++17 -O3 -pthread -o textgen src/*.cpp -I./include
```

### MSVC (Windows)

```cmd
# Visual Studio command prompt
cl /std:latest /O2 /EHsc /W4 /Fo:obj\ src\*.cpp /I include /link Threads.lib
```

## Installation

### System-wide installation

```bash
# Copy to /usr/local/bin
sudo cp textgen /usr/local/bin/
sudo chmod 755 /usr/local/bin/textgen

# Or install with make
cd build
sudo make install

# Verify
which textgen
textgen --version
```

### User-only installation

```bash
# Copy to ~/.local/bin
mkdir -p ~/.local/bin
cp textgen ~/.local/bin/

# Add to PATH (add to ~/.bashrc)
echo 'export PATH="$HOME/.local/bin:$PATH"' >> ~/.bashrc
source ~/.bashrc

# Verify
textgen --version
```

### Development installation (symlink)

```bash
# Create symlink for active development
ln -s /home/darwin/postmo/babel/textgen ~/bin/textgen
```

## Testing

### Run unit tests

```bash
# Compile tests
g++ -std=c++17 -O2 -Wall -Wextra -pthread \
    tests/test_all.cpp src/utils.cpp src/generator.cpp \
    src/word_checker.cpp src/statistics.cpp src/config.cpp \
    src/output_writer.cpp -I./include -o test_runner

# Execute tests
./test_runner

# Expected output: "All Tests Passed!"
```

### Run functional tests

```bash
# Test basic functionality
./textgen --help
./textgen --version
./textgen --count 10 --length 50 --quiet

# Test file output
./textgen --count 100 --min-words 1 --save /tmp/test.txt --quiet
wc -l /tmp/test.txt

# Test filters
./textgen --count 1000 --min-words 2 --contains "the" --quiet

# Test multi-threading
./textgen --count 10000 --threads 4 --quiet
```

## Troubleshooting

### Missing C++17 support

```bash
# Check compiler version
g++ --version

# If using old GCC, try:
g++ -std=c++1z -O3 -pthread -o textgen src/*.cpp -I./include

# Or update:
sudo apt-get install g++-9  # Ubuntu/Debian
brew install gcc@9           # macOS
```

### Threading library not found

```bash
# Ensure pthread is linked
g++ -std=c++17 -O3 -pthread -o textgen src/*.cpp -I./include

# Or on some systems:
g++ -std=c++17 -O3 -pthreads -o textgen src/*.cpp -I./include
```

### Compilation errors

```bash
# Verify file structure
ls -la include/
ls -la src/

# Check for missing includes
g++ -std=c++17 -O3 -I./include -c src/*.cpp -Wall

# Get verbose output
g++ -std=c++17 -O3 -v -pthread -o textgen src/*.cpp -I./include 2>&1 | head -30
```

## Performance Build

Optimize for your specific CPU:

```bash
# Detect CPU features and optimize
g++ -std=c++17 -O3 -march=native -mtune=native -pthread \
    -o textgen src/*.cpp -I./include

# This can provide 5-10% performance improvement
```

## Cross-compilation

### For different architecture

```bash
# ARM (Raspberry Pi, etc.)
arm-linux-gnueabihf-g++ -std=c++17 -O3 -pthread \
    -o textgen src/*.cpp -I./include

# ARM64
aarch64-linux-gnu-g++ -std=c++17 -O3 -pthread \
    -o textgen src/*.cpp -I./include
```

## Docker Build

### Create Dockerfile

```dockerfile
FROM ubuntu:20.04

RUN apt-get update && apt-get install -y \
    g++ \
    cmake \
    && rm -rf /var/lib/apt/lists/*

COPY . /app
WORKDIR /app

RUN g++ -std=c++17 -O3 -pthread -o textgen src/*.cpp -I./include

ENTRYPOINT ["./textgen"]
```

### Build and run

```bash
docker build -t textgen .
docker run textgen --help
docker run textgen --count 100 --quiet
```

## Binary Size Optimization

```bash
# Build with no debug symbols and link-time optimization
g++ -std=c++17 -O3 -flto -pthread \
    -o textgen src/*.cpp -I./include

# Strip symbols
strip textgen

# Check size
ls -lh textgen
# Should be ~200-400 KB
```

## Building with Address Sanitizer (Debug)

```bash
# Detect memory issues
g++ -std=c++17 -g -O1 -fsanitize=address -pthread \
    -o textgen_asan src/*.cpp -I./include

./textgen_asan --count 1000
```

## Building with Thread Sanitizer

```bash
# Detect threading issues
g++ -std=c++17 -g -O1 -fsanitize=thread -pthread \
    -o textgen_tsan src/*.cpp -I./include

./textgen_tsan --threads 4 --count 100
```

## Packaging

### Create distribution tarball

```bash
tar czf textgen-1.0.tar.gz \
    --exclude='*.o' --exclude='build' \
    --exclude='.git' \
    textgen/

# For binary distribution
mkdir textgen-1.0-bin
cp textgen README.md EXAMPLES.md LICENSE textgen-1.0-bin/
tar czf textgen-1.0-bin.tar.gz textgen-1.0-bin/
```

### Create Debian package

```bash
# Structure
mkdir -p textgen-1.0/DEBIAN
mkdir -p textgen-1.0/usr/local/bin

# Control file
cat > textgen-1.0/DEBIAN/control << EOF
Package: textgen
Version: 1.0
Architecture: amd64
Maintainer: Developer <dev@example.com>
Description: Random text generator inspired by Library of Babel
EOF

# Copy binary
cp textgen textgen-1.0/usr/local/bin/

# Build package
dpkg-deb --build textgen-1.0
dpkg -i textgen-1.0.deb
```

## Verification

After building, verify everything works:

```bash
# Check binary information
file textgen
ldd textgen  # Show dependencies

# Run help
./textgen --help

# Run version
./textgen --version

# Quick functionality test
./textgen --count 5 --quiet

# Performance test
time ./textgen --count 100000 --delay 0 --quiet
```

## Cleaning Build

```bash
# Remove build artifacts
rm -rf build
rm -f textgen textgen_debug textgen_asan *.o

# Clean source directory
make -C build clean  # If using CMake
```

## CI/CD Integration

### GitHub Actions example

```yaml
name: Build and Test

on: [push, pull_request]

jobs:
  build:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v2
      - name: Build
        run: |
          g++ -std=c++17 -O3 -pthread -o textgen src/*.cpp -I./include
      - name: Test
        run: |
          g++ -std=c++17 -O2 -pthread tests/test_all.cpp \
              src/utils.cpp src/generator.cpp src/word_checker.cpp \
              src/statistics.cpp src/config.cpp src/output_writer.cpp \
              -I./include -o test_runner
          ./test_runner
```

---

For issues or questions about building, please check the main README.md or create an issue.
