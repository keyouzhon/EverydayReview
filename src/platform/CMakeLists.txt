add_library(platform_lib STATIC
    file_system_adapter.cpp
    console_adapter.cpp
)

target_include_directories(platform_lib PUBLIC 
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
)

if(WIN32)
    target_compile_definitions(platform_lib PRIVATE _WIN32_WINNT=0x0601)
endif()
