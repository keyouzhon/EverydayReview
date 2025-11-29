cmake_minimum_required(VERSION 3.16)
project(NoteReviewSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Platform-specific settings
if(WIN32)
    add_compile_definitions(NOMINMAX _WIN32_WINNT=0x0601)
    add_compile_options(/utf-8)
elseif(UNIX)
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Third-party libraries
# nlohmann/json (header-only)
if(EXISTS ${CMAKE_SOURCE_DIR}/third_party/json/include)
    include_directories(${CMAKE_SOURCE_DIR}/third_party/json/include)
    message(STATUS "Found nlohmann/json in third_party")
else()
    message(WARNING "nlohmann/json not found in third_party. Please install it (see third_party/json/README.md)")
endif()

# RapidCheck (for property-based testing)
if(EXISTS ${CMAKE_SOURCE_DIR}/third_party/rapidcheck/include)
    include_directories(${CMAKE_SOURCE_DIR}/third_party/rapidcheck/include)
    if(EXISTS ${CMAKE_SOURCE_DIR}/third_party/rapidcheck/lib)
        link_directories(${CMAKE_SOURCE_DIR}/third_party/rapidcheck/lib)
    endif()
    message(STATUS "Found RapidCheck in third_party")
else()
    message(WARNING "RapidCheck not found in third_party. Please install it (see third_party/rapidcheck/README.md)")
endif()

# Module directories
add_subdirectory(src/platform)
add_subdirectory(src/data)
add_subdirectory(src/business)
add_subdirectory(src/ui)

# Main executable
add_executable(review_system src/main.cpp)
target_link_libraries(review_system 
    platform_lib 
    data_lib 
    business_lib 
    ui_lib
)

# Include directories
target_include_directories(review_system PRIVATE 
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
)

# Platform-specific linking
if(WIN32)
    target_compile_definitions(review_system PRIVATE _WIN32_WINNT=0x0601)
elseif(UNIX)
    target_link_libraries(review_system pthread)
endif()

# Testing support
option(BUILD_TESTS "Build test suite" ON)
if(BUILD_TESTS)
    enable_testing()
    if(EXISTS ${CMAKE_SOURCE_DIR}/tests)
        add_subdirectory(tests)
    endif()
endif()
