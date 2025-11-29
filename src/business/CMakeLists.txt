add_library(business_lib STATIC
    review_scheduler.cpp
    session_manager.cpp
    content_hash_manager.cpp
    statistics_calculator.cpp
)

target_include_directories(business_lib PUBLIC 
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(business_lib data_lib platform_lib)
