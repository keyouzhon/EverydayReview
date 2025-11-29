# nlohmann/json

This directory should contain the nlohmann/json library (header-only).

## Installation

### Option 1: Download directly
Download the single-header file from:
https://github.com/nlohmann/json/releases/latest

Place `json.hpp` in the `include/nlohmann/` directory.

### Option 2: Using vcpkg
```bash
vcpkg install nlohmann-json
```

### Option 3: Using git submodule
```bash
git submodule add https://github.com/nlohmann/json.git third_party/json
```

## Expected Structure
```
third_party/json/
└── include/
    └── nlohmann/
        └── json.hpp
```
