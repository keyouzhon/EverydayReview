# Integration tests

# Application integration test
add_executable(test_application test_application.cpp)
target_include_directories(test_application PRIVATE 
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
)
add_test(NAME ApplicationTest COMMAND test_application)
