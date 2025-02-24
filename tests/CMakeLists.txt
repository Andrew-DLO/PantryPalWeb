cmake_minimum_required(VERSION 3.2)
project(unit-test-exercise)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/lib")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/lib")

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++1y")

# Locate GoogleTest and GoogleMock
add_subdirectory(${CMAKE_SOURCE_DIR}/googletest)

# Include necessary directories
include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${CMAKE_SOURCE_DIR}/googletest/include)
include_directories(${CMAKE_SOURCE_DIR}/googletest/googlemock/include)

# Add test executable
add_executable(runTests test.cpp)

# Link test executable with GoogleTest and GoogleMock
target_link_libraries(runTests gtest gtest_main gmock gmock_main pthread)

# Enable testing framework
enable_testing()

# Register the test executable with CTest
add_test(NAME PantryPalTests COMMAND runTests)
