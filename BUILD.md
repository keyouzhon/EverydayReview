# Build Instructions

This document provides instructions for building the Note Review System on Windows and Linux.

## Prerequisites

### Required
- CMake 3.16 or higher
- C++20 compatible compiler:
  - Windows: MSVC 2019+ or MinGW-w64 with GCC 10+
  - Linux: GCC 10+ or Clang 11+

### Third-Party Libraries
- nlohmann/json (header-only)
- RapidCheck (for property-based testing)

See `third_party/README.md` for installation instructions.

## Quick Start

### Windows (MSVC)

```cmd
# Create build directory
mkdir build
cd build

# Configure
cmake .. -G "Visual Studio 16 2019" -A x64

# Build
cmake --build . --config Release

# Run
.\Release\review_system.exe
```

### Windows (MinGW)

```cmd
# Create build directory
mkdir build
cd build

# Configure
cmake .. -G "MinGW Makefiles"

# Build
cmake --build .

# Run
.\review_system.exe
```

### Linux

```bash
# Create build directory
mkdir build
cd build

# Configure
cmake ..

# Build
cmake --build . -j$(nproc)

# Run
./review_system
```

## Build Options

### Release Build
```bash
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build .
```

### Debug Build
```bash
cmake .. -DCMAKE_BUILD_TYPE=Debug
cmake --build .
```

### Disable Tests
```bash
cmake .. -DBUILD_TESTS=OFF
cmake --build .
```

## Running Tests

```bash
# Build with tests enabled (default)
cmake .. -DBUILD_TESTS=ON
cmake --build .

# Run all tests
ctest

# Run tests with verbose output
ctest --verbose
```

## Project Structure

```
note-review-system/
├── CMakeLists.txt           # Main build configuration
├── BUILD.md                 # This file
├── README.md                # Project documentation
├── include/                 # Public headers
│   └── models.h
├── src/                     # Source code
│   ├── main.cpp
│   ├── platform/            # Platform abstraction layer
│   ├── data/                # Data access layer
│   ├── business/            # Business logic layer
│   └── ui/                  # Presentation layer
├── tests/                   # Test suite
│   ├── unit/                # Unit tests
│   ├── property/            # Property-based tests
│   └── integration/         # Integration tests
└── third_party/             # Third-party dependencies
    ├── json/                # nlohmann/json
    └── rapidcheck/          # RapidCheck
```

## Advanced Build Options

### Using vcpkg

vcpkg is a C++ package manager that simplifies dependency management:

```bash
# Install vcpkg
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg
./bootstrap-vcpkg.sh  # Linux
.\bootstrap-vcpkg.bat  # Windows

# Install dependencies
./vcpkg install nlohmann-json rapidcheck

# Build with vcpkg
cmake .. -DCMAKE_TOOLCHAIN_FILE=[vcpkg root]/scripts/buildsystems/vcpkg.cmake
cmake --build .
```

### Static vs Dynamic Linking

By default, the project uses static linking for modules. To change:

```bash
cmake .. -DBUILD_SHARED_LIBS=ON
```

### Custom Install Prefix

```bash
cmake .. -DCMAKE_INSTALL_PREFIX=/custom/path
cmake --build .
cmake --install .
```

## Troubleshooting

### Missing Third-Party Libraries

If you see warnings about missing libraries during configuration:

1. **Install nlohmann/json**:
   - Download from https://github.com/nlohmann/json/releases
   - Place `json.hpp` in `third_party/json/include/nlohmann/`
   - Or use vcpkg: `vcpkg install nlohmann-json`

2. **Install RapidCheck** (optional, for property tests):
   - See `third_party/rapidcheck/README.md` for detailed instructions
   - Or use vcpkg: `vcpkg install rapidcheck`

### Windows UTF-8 Issues

If you encounter UTF-8 encoding issues on Windows:
- Ensure you're using MSVC with `/utf-8` flag (already configured in CMake)
- Set console code page before running: `chcp 65001`
- Check Windows Terminal settings for UTF-8 support
- Verify source files are saved as UTF-8

### Linux Linking Errors

If you encounter linking errors on Linux:
- Ensure pthread is available: `sudo apt-get install libpthread-stubs0-dev`
- Check that all module libraries are built correctly
- Verify GCC/Clang version supports C++20
- Try: `sudo apt-get install build-essential`

### CMake Configuration Errors

**"Could not find C++20 compiler"**:
- Update your compiler to a supported version
- Specify compiler explicitly: `cmake .. -DCMAKE_CXX_COMPILER=g++-11`

**"nlohmann/json not found"**:
- Check `third_party/json/include/nlohmann/json.hpp` exists
- Or install via vcpkg
- Or set include path: `cmake .. -DJSON_INCLUDE_DIR=/path/to/json`

**"RapidCheck not found"** (warning only):
- Property tests will be disabled
- Install RapidCheck to enable property-based testing
- Or disable tests: `cmake .. -DBUILD_TESTS=OFF`

### Build Errors

**"undefined reference to pthread_create"**:
```bash
# Linux: Install pthread
sudo apt-get install libpthread-stubs0-dev
```

**"error C2039: 'filesystem': is not a member of 'std'"**:
- Ensure C++20 is enabled (check CMakeLists.txt)
- Update compiler to support C++20

**"fatal error: nlohmann/json.hpp: No such file or directory"**:
- Install nlohmann/json as described above
- Check include paths in CMakeLists.txt

### Runtime Errors

**"Failed to load review plan"**:
- Check file permissions
- Verify file format (TSV with correct columns)
- Check for file corruption

**"Session state corrupted"**:
- Delete session file and restart
- System will create new session automatically

**"Cannot write to file"**:
- Check directory permissions
- Ensure disk space available
- Verify file is not locked by another process

## Platform-Specific Notes

### Windows
- Uses Windows API for file creation time retrieval
- Requires `_WIN32_WINNT=0x0601` (Windows 7+)
- UTF-8 support enabled via `/utf-8` compiler flag

### Linux
- Uses POSIX APIs for file operations
- Requires pthread for threading support
- Standard UTF-8 terminal support

## Clean Build

To perform a clean build:

```bash
# Remove build directory
rm -rf build  # Linux/macOS
rmdir /s /q build  # Windows

# Rebuild
mkdir build
cd build
cmake ..
cmake --build .
```

## Continuous Integration

### GitHub Actions Example

```yaml
name: Build and Test

on: [push, pull_request]

jobs:
  build:
    strategy:
      matrix:
        os: [ubuntu-latest, windows-latest]
        
    runs-on: ${{ matrix.os }}
    
    steps:
    - uses: actions/checkout@v2
    
    - name: Install dependencies (Ubuntu)
      if: runner.os == 'Linux'
      run: |
        sudo apt-get update
        sudo apt-get install -y build-essential cmake
        
    - name: Configure
      run: |
        mkdir build
        cd build
        cmake ..
        
    - name: Build
      run: cmake --build build
      
    - name: Test
      run: |
        cd build
        ctest --verbose
```

## Performance Optimization

### Compiler Optimizations

**Release Build with Optimizations**:
```bash
cmake .. -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_FLAGS="-O3 -march=native"
cmake --build .
```

**Profile-Guided Optimization (PGO)**:
```bash
# 1. Build with instrumentation
cmake .. -DCMAKE_CXX_FLAGS="-fprofile-generate"
cmake --build .

# 2. Run typical workload
./review_system

# 3. Rebuild with profile data
cmake .. -DCMAKE_CXX_FLAGS="-fprofile-use"
cmake --build .
```

### Link-Time Optimization (LTO)

```bash
cmake .. -DCMAKE_INTERPROCEDURAL_OPTIMIZATION=ON
cmake --build .
```

## Cross-Compilation

### Building for Different Architectures

**ARM64 on x64 Linux**:
```bash
cmake .. -DCMAKE_TOOLCHAIN_FILE=arm64-toolchain.cmake
cmake --build .
```

**32-bit on 64-bit Windows**:
```cmd
cmake .. -G "Visual Studio 16 2019" -A Win32
cmake --build .
```

## Packaging

### Creating Distribution Package

**Linux (tar.gz)**:
```bash
cmake --build . --target package
# Creates review_system-1.0.0-Linux.tar.gz
```

**Windows (ZIP)**:
```cmd
cmake --build . --target package
REM Creates review_system-1.0.0-Windows.zip
```

### Installation

```bash
# Install to system
sudo cmake --install .

# Install to custom location
cmake --install . --prefix /opt/review_system
```

## Development Tips

### Fast Incremental Builds

```bash
# Use ninja for faster builds
cmake .. -G Ninja
ninja

# Parallel builds with make
cmake --build . -j$(nproc)  # Linux
cmake --build . -j%NUMBER_OF_PROCESSORS%  # Windows
```

### Compile Commands for IDEs

```bash
# Generate compile_commands.json for clangd, VSCode, etc.
cmake .. -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
```

### Verbose Build Output

```bash
cmake --build . --verbose
# Or with make
make VERBOSE=1
```
