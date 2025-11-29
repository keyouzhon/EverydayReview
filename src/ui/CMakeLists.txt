add_library(ui_lib STATIC
    interactive_shell.cpp
    table_renderer.cpp
    statistics_display.cpp
)

target_include_directories(ui_lib PUBLIC 
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(ui_lib business_lib data_lib platform_lib)
