cmake_minimum_required(VERSION 3.2)
project(IngredientClass)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_FLAGS --coverage)
set(CMAKE_CXX_FLAGS "-g -O0 -Wall -fprofile-arcs -ftest-coverage")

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
add_library(IngredientLib src/ingredient.cpp)

# Add test executables
add_executable(runNavigationTests tests/test.cpp src/mainMenu.cpp src/recipeScreen.cpp src/inventory.cpp src/groceryList.cpp src/recipe.cpp)
add_executable(runTests tests/groceryListTests.cpp tests/RecipeClassTests.cpp tests/RecipeScreenTests.cpp tests/test.cpp tests/ingredientClassTest.cpp tests/invTests.cpp  
    src/groceryList.cpp src/ingredient.cpp src/inventory.cpp src/mainMenu.cpp src/recipe.cpp src/recipeScreen.cpp)
add_executable(runMainFunctionTests src/main.cpp src/mainMenu.cpp src/inventory.cpp src/recipeScreen.cpp src/recipe.cpp src/groceryList.cpp)
add_executable(runRecipeClassTests tests/RecipeClassTests.cpp src/recipe.cpp src/inventory.cpp src/ingredient.cpp src/groceryList.cpp)
add_executable(runRecipeScreenTests tests/RecipeScreenTests.cpp src/recipeScreen.cpp src/recipe.cpp src/inventory.cpp src/ingredient.cpp src/groceryList.cpp)
add_executable(runInventoryTests tests/invTests.cpp src/inventory.cpp src/ingredient.cpp )
add_executable(runGroceryTests tests/groceryListTests.cpp src/groceryList.cpp src/inventory.cpp src/ingredient.cpp)

# Link test executables with IngredientLib, GoogleTest, and GoogleMock
target_link_libraries(runNavigationTests IngredientLib gtest gtest_main gmock gmock_main pthread gcov)
target_link_libraries(runTests IngredientLib gtest gtest_main gmock gmock_main pthread gcov)
target_link_libraries(runMainFunctionTests IngredientLib gtest gtest_main gmock gmock_main pthread gcov)
target_link_libraries(runRecipeClassTests IngredientLib gtest gtest_main gmock gmock_main pthread gcov)
target_link_libraries(runRecipeScreenTests IngredientLib gtest gtest_main gmock gmock_main pthread gcov)
target_link_libraries(runInventoryTests IngredientLib gtest gtest_main gmock gmock_main pthread gcov)
target_link_libraries(runGroceryTests IngredientLib gtest gtest_main gmock gmock_main pthread gcov)

# Enable testing framework
enable_testing()

# Register the test executables with CTest
add_test(NAME NavigationTests COMMAND runNavigationTests)
add_test(NAME IngredientTests COMMAND runTests)
add_test(NAME MainTests COMMAND runMainFunctionTests)
add_test(NAME RecipeClassTests COMMAND runRecipeClassTests)
add_test(NAME RecipeScreenTests COMMAND runRecipeScreenTests)
add_test(NAME InventoryTests COMMAND runInventoryTests)
add_test(NAME GroceryTests COMMAND runGroceryTests)

enable_testing()
