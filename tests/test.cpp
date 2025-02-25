#define TESTING  // Define TESTING before including anything

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <sstream>
#include "../header/mainMenu.h"  // Include only the header, NOT main.cpp

using ::testing::AtLeast;

// Mock class for InventoryScreen
class MockInventory {
public:
    MOCK_METHOD(void, run, (), ());
};

// Mock class for RecipeScreen
class MockRecipe {
public:
    MOCK_METHOD(void, run, (), ());
};

// Mock class for GroceryListScreen
class MockGroceryList {
public:
    MOCK_METHOD(void, run, (), ());
};

// Override real `run()` functions at runtime
namespace inventory {
    MockInventory* mockInventory = nullptr;
    void run() {
        if (mockInventory) mockInventory->run();
    }
}

namespace recipe {
    MockRecipe* mockRecipe = nullptr;
    void run() {
        if (mockRecipe) mockRecipe->run();
    }
}

namespace grocerylist {
    MockGroceryList* mockGroceryList = nullptr;
    void run() {
        if (mockGroceryList) mockGroceryList->run();
    }
}

// Test Inventory Navigation with Mock
TEST(MainNavigationTest, NavigatesToInventory) {
    MockInventory mockInventory;
    inventory::mockInventory = &mockInventory;

    EXPECT_CALL(mockInventory, run()).Times(AtLeast(1));

    std::istringstream input("1\n4\n");  // Select Inventory, then Exit
    std::cin.rdbuf(input.rdbuf());

    ASSERT_NO_THROW(mainMenu());
}

// Test Recipe Navigation with Mock
TEST(MainNavigationTest, NavigatesToRecipe) {
    MockRecipe mockRecipe;
    recipe::mockRecipe = &mockRecipe;

    EXPECT_CALL(mockRecipe, run()).Times(AtLeast(1));

    std::istringstream input("2\n4\n");  // Select Recipe, then Exit
    std::cin.rdbuf(input.rdbuf());

    ASSERT_NO_THROW(mainMenu());
}

// Test Grocery List Navigation with Mock
TEST(MainNavigationTest, NavigatesToGroceryList) {
    MockGroceryList mockGroceryList;
    grocerylist::mockGroceryList = &mockGroceryList;

    EXPECT_CALL(mockGroceryList, run()).Times(AtLeast(1));

    std::istringstream input("3\n4\n");  // Select Grocery List, then Exit
    std::cin.rdbuf(input.rdbuf());

    ASSERT_NO_THROW(mainMenu());
}

// Test Exiting the Program
TEST(MainNavigationTest, ExitsProgram) {
    std::istringstream input("4\n");  // Select Exit
    std::cin.rdbuf(input.rdbuf());

    ASSERT_NO_THROW(mainMenu());
}

// Run Tests
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
