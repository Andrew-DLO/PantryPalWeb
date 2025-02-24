cmake_minimum_required(VERSION 3.2)
project(unit-test-exercise)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/lib")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/lib")

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++1y")

add_subdirectory(${CMAKE_SOURCE_DIR}/googletest)

include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${CMAKE_SOURCE_DIR}/googletest/include)
include_directories(${CMAKE_SOURCE_DIR}/googletest/googlemock/include)

# Define TESTING when compiling tests
add_executable(runTests tests/test.cpp src/mainMenu.cpp src/main.cpp)
target_compile_definitions(runTests PRIVATE TESTING)

target_link_libraries(runTests gtest gmock pthread)

enable_testing()
add_test(NAME PantryPalTests COMMAND runTests)
