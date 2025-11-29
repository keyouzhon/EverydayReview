add_library(data_lib STATIC
    review_plan_repository.cpp
    session_state_repository.cpp
    hash_map_repository.cpp
    file_discovery.cpp
)

target_include_directories(data_lib PUBLIC 
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/third_party/json/include
)

target_link_libraries(data_lib platform_lib)
