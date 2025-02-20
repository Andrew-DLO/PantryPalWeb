#include <gmock/gmock.h>

using ::testing::AtLeast;

// Mock class for InventoryScreen
class MockInventoryScreen {
public:
    MOCK_METHOD(void, run, (), ());
};

// Mock class for RecipeScreen
class MockRecipeScreen {
public:
    MOCK_METHOD(void, run, (), ());
};

// Mock class for GroceryListScreen
class MockGroceryListScreen {
public:
    MOCK_METHOD(void, run, (), ());
};

// Test case for Inventory Screen with Mock
TEST(ScreenNavigationTest, InventoryScreenTest) {
    MockInventoryScreen mockInventory;
    EXPECT_CALL(mockInventory, run()).Times(::testing::AtLeast(1));
    ASSERT_NO_THROW(mockInventory.run());
}

// Test case for Recipe Screen with Mock
TEST(ScreenNavigationTest, RecipeScreenTest) {
    MockRecipeScreen mockRecipe;
    EXPECT_CALL(mockRecipe, run()).Times(::testing::AtLeast(1));
    ASSERT_NO_THROW(mockRecipe.run());
}

// Test case for Grocery List Screen with Mock
TEST(ScreenNavigationTest, GroceryListScreenTest) {
    MockGroceryListScreen mockGrocery;
    EXPECT_CALL(mockGrocery, run()).Times(::testing::AtLeast(1));
    ASSERT_NO_THROW(mockGrocery.run());
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
