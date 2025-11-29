# RapidCheck

This directory should contain the RapidCheck library for property-based testing in C++.

## Installation

### Option 1: Using vcpkg
```bash
vcpkg install rapidcheck
```

### Option 2: Build from source
```bash
git clone https://github.com/emil-e/rapidcheck.git third_party/rapidcheck
cd third_party/rapidcheck
mkdir build && cd build
cmake ..
cmake --build .
cmake --install . --prefix ../install
```

### Option 3: Using git submodule
```bash
git submodule add https://github.com/emil-e/rapidcheck.git third_party/rapidcheck
```

## Expected Structure
```
third_party/rapidcheck/
├── include/
│   └── rapidcheck/
│       └── rapidcheck.h
└── lib/
    └── librapidcheck.a (or rapidcheck.lib on Windows)
```

## Note
RapidCheck requires building. After installation, update the CMakeLists.txt to link against the library.
