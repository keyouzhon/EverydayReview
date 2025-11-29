# Test suite for Note Review System

# Unit tests
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/unit)
    add_subdirectory(unit)
endif()

# Property-based tests (using RapidCheck)
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/property)
    add_subdirectory(property)
endif()

# Integration tests
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/integration)
    add_subdirectory(integration)
endif()
