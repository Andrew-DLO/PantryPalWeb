cmake_minimum_required(VERSION 3.2)
project(IngredientClass)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}/bin)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}/lib)

# Locate GoogleTest
add_subdirectory(${CMAKE_SOURCE_DIR}/googletest) 

# Include necessary directories
include_directories(${CMAKE_SOURCE_DIR}/header)
include_directories(${CMAKE_SOURCE_DIR}/googletest/googletest/include)
include_directories(${CMAKE_SOURCE_DIR}/googletest/googlemock/include)

# Add the main library
add_library(IngredientLib src/Ingredient.cpp)

# Add main executable (DO NOT compile this for tests)
add_executable(runMain src/main.cpp src/mainMenu.cpp)
target_link_libraries(runMain IngredientLib)

# Add test executables
add_executable(runTests tests/ingredientClassTest.cpp)
add_executable(runMainFunctionTests tests/test.cpp src/mainMenu.cpp)  # No main.cpp here!

# Link test executables with IngredientLib, GoogleTest, and GoogleMock
target_link_libraries(runTests IngredientLib gtest gtest_main gmock gmock_main pthread)
target_link_libraries(runMainFunctionTests IngredientLib gtest gtest_main gmock gmock_main pthread)

# Enable testing framework
enable_testing()

# Register the test executables with CTest
add_test(NAME IngredientTests COMMAND runTests)
add_test(NAME MainTests COMMAND runMainFunctionTests)

enable_testing()
