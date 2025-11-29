# Third-Party Libraries

This directory contains third-party dependencies for the Note Review System.

## Required Libraries

### 1. nlohmann/json (Header-only)
- **Purpose**: JSON serialization/deserialization
- **License**: MIT
- **Repository**: https://github.com/nlohmann/json
- **Installation**: See `json/README.md`

### 2. RapidCheck
- **Purpose**: Property-based testing framework
- **License**: BSD-2-Clause
- **Repository**: https://github.com/emil-e/rapidcheck
- **Installation**: See `rapidcheck/README.md`

## Quick Setup

### Using vcpkg (Recommended)
```bash
# Install vcpkg if not already installed
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg
./bootstrap-vcpkg.sh  # or bootstrap-vcpkg.bat on Windows

# Install dependencies
./vcpkg install nlohmann-json rapidcheck
```

### Manual Installation
1. Download nlohmann/json single header from releases
2. Place in `json/include/nlohmann/json.hpp`
3. Build RapidCheck from source (see rapidcheck/README.md)

## Integration with CMake

The main CMakeLists.txt includes these directories:
```cmake
include_directories(${CMAKE_SOURCE_DIR}/third_party/json/include)
include_directories(${CMAKE_SOURCE_DIR}/third_party/rapidcheck/include)
```

For RapidCheck linking, you may need to add:
```cmake
link_directories(${CMAKE_SOURCE_DIR}/third_party/rapidcheck/lib)
target_link_libraries(your_test_target rapidcheck)
```
