# Unit tests

# Platform abstraction layer tests
add_executable(test_platform test_platform.cpp)
target_link_libraries(test_platform platform_lib)
add_test(NAME PlatformTest COMMAND test_platform)
set_tests_properties(PlatformTest PROPERTIES WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

# UTF-8 rendering test
add_executable(test_utf8_rendering test_utf8_rendering.cpp)
target_link_libraries(test_utf8_rendering platform_lib)
add_test(NAME UTF8RenderingTest COMMAND test_utf8_rendering)

# Serialization tests
add_executable(test_serialization test_serialization.cpp)
target_include_directories(test_serialization PRIVATE 
    ${CMAKE_SOURCE_DIR}/include
)
if(EXISTS ${CMAKE_SOURCE_DIR}/third_party/json/include)
    target_include_directories(test_serialization PRIVATE ${CMAKE_SOURCE_DIR}/third_party/json/include)
endif()
add_test(NAME SerializationTest COMMAND test_serialization)

# Data access layer tests
add_executable(test_data_access test_data_access.cpp)
target_link_libraries(test_data_access data_lib platform_lib)
target_include_directories(test_data_access PRIVATE 
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
)
if(EXISTS ${CMAKE_SOURCE_DIR}/third_party/json/include)
    target_include_directories(test_data_access PRIVATE ${CMAKE_SOURCE_DIR}/third_party/json/include)
endif()
add_test(NAME DataAccessTest COMMAND test_data_access)

# Review scheduler tests
add_executable(test_review_scheduler test_review_scheduler.cpp)
target_link_libraries(test_review_scheduler business_lib)
target_include_directories(test_review_scheduler PRIVATE 
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
)
add_test(NAME ReviewSchedulerTest COMMAND test_review_scheduler)

# Content hash manager tests
add_executable(test_content_hash test_content_hash.cpp)
target_link_libraries(test_content_hash business_lib)
target_include_directories(test_content_hash PRIVATE 
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
)
add_test(NAME ContentHashTest COMMAND test_content_hash)

# Session manager tests
add_executable(test_session_manager test_session_manager.cpp)
target_link_libraries(test_session_manager business_lib)
target_include_directories(test_session_manager PRIVATE 
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
)
if(EXISTS ${CMAKE_SOURCE_DIR}/third_party/json/include)
    target_include_directories(test_session_manager PRIVATE ${CMAKE_SOURCE_DIR}/third_party/json/include)
endif()
add_test(NAME SessionManagerTest COMMAND test_session_manager)

# Statistics calculator tests
add_executable(test_statistics_calculator test_statistics_calculator.cpp)
target_link_libraries(test_statistics_calculator business_lib)
target_include_directories(test_statistics_calculator PRIVATE 
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
)
add_test(NAME StatisticsCalculatorTest COMMAND test_statistics_calculator)

# Table renderer tests
add_executable(test_table_renderer test_table_renderer.cpp)
target_link_libraries(test_table_renderer ui_lib)
target_include_directories(test_table_renderer PRIVATE 
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
)
add_test(NAME TableRendererTest COMMAND test_table_renderer)

# Statistics display tests
add_executable(test_statistics_display test_statistics_display.cpp)
target_link_libraries(test_statistics_display ui_lib)
target_include_directories(test_statistics_display PRIVATE 
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
)
add_test(NAME StatisticsDisplayTest COMMAND test_statistics_display)

# Interactive shell tests
add_executable(test_interactive_shell test_interactive_shell.cpp)
target_link_libraries(test_interactive_shell ui_lib)
target_include_directories(test_interactive_shell PRIVATE 
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
)
if(EXISTS ${CMAKE_SOURCE_DIR}/third_party/json/include)
    target_include_directories(test_interactive_shell PRIVATE ${CMAKE_SOURCE_DIR}/third_party/json/include)
endif()
add_test(NAME InteractiveShellTest COMMAND test_interactive_shell)
