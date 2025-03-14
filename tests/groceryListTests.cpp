#include "../header/groceryList.h"
#include "../header/inventory.h"
#include "../header/ingredient.h"
#include <gtest/gtest.h>
#include <sstream>

class GroceryListTest : public ::testing::Test {
protected:
    Inventory inventory;
};

TEST_F(GroceryListTest, AddIngredient) {
    GroceryList groceryList(&inventory);
    istringstream input("Apple\n5\n");
    cin.rdbuf(input.rdbuf());
    groceryList.addIngredient();
    EXPECT_FALSE(groceryList.getGroceryItems().empty());
}

TEST_F(GroceryListTest, DeleteIngredient) {
    GroceryList groceryList(&inventory);
    istringstream input("Apple\n5\n");
    cin.rdbuf(input.rdbuf());
    groceryList.addIngredient();
    groceryList.deleteIngredient("Apple");
    EXPECT_TRUE(groceryList.getGroceryItems().empty());
}

TEST_F(GroceryListTest, EditIngredient) {
    GroceryList groceryList(&inventory);
    istringstream input("Apple\n5\nApple\nY\nBanana\nY\n10\nN\n");
    cin.rdbuf(input.rdbuf());
    groceryList.addIngredient();
    groceryList.editIngredient();
    EXPECT_EQ(groceryList.getGroceryItems()[0].getName(), "BANANA");
    EXPECT_EQ(groceryList.getGroceryItems()[0].getQuantity(), 10);
}

TEST_F(GroceryListTest, CheckExist) {
    GroceryList groceryList(&inventory);
    istringstream input("Apple\n5\n");
    cin.rdbuf(input.rdbuf());
    groceryList.addIngredient();
    EXPECT_TRUE(groceryList.checkExist("APPLE"));
}

TEST_F(GroceryListTest, IsValidQuantity) {
    GroceryList groceryList(&inventory);
    EXPECT_FALSE(groceryList.isValidQuantity(-5));
    EXPECT_TRUE(groceryList.isValidQuantity(10));
}

TEST_F(GroceryListTest, PurchaseIngredient) {
    GroceryList groceryList(&inventory);
    istringstream input("Apple\n5\nApple\n03/20/2025\n");
    cin.rdbuf(input.rdbuf());
    groceryList.addIngredient();
    groceryList.purchaseIngredient();
    EXPECT_TRUE(groceryList.getGroceryItems().empty());
}

TEST_F(GroceryListTest, PurchaseAll) {
    GroceryList groceryList(&inventory);
    istringstream input("Apple\n5\nBanana\n3\n03/20/2025\n03/21/2025\n");
    cin.rdbuf(input.rdbuf());
    groceryList.addIngredient();
    groceryList.addIngredient();
    groceryList.purchaseAll();
    EXPECT_TRUE(groceryList.getGroceryItems().empty());
}

TEST_F(GroceryListTest, DisplayGroceryList) {
    GroceryList groceryList(&inventory);
    istringstream input("Apple\n5\n");
    cin.rdbuf(input.rdbuf());
    groceryList.addIngredient();
    testing::internal::CaptureStdout();
    groceryList.displayGroceryList();
    string output = testing::internal::GetCapturedStdout();
    EXPECT_FALSE(output.empty());
}

TEST_F(GroceryListTest, DeleteIngredientFromEmptyList) {
    GroceryList groceryList(&inventory);

    testing::internal::CaptureStdout();
    groceryList.deleteIngredient();
    string output = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(output.find("Grocery List is empty, cannot delete any ingredients.") != string::npos);
}

TEST_F(GroceryListTest, DeleteExistingIngredient) {
    GroceryList groceryList(&inventory);
    groceryList.addIngredient("SUGAR", 2.0);

    // Verify it exists before deletion
    EXPECT_TRUE(groceryList.checkExist("SUGAR"));

    // Simulate user input for deletion
    istringstream input("SUGAR\n");
    cin.rdbuf(input.rdbuf());

    groceryList.deleteIngredient();

    // Verify it no longer exists after deletion
    EXPECT_FALSE(groceryList.checkExist("SUGAR"));
}

TEST_F(GroceryListTest, DeleteNonExistingIngredient) {
    GroceryList groceryList(&inventory);
    groceryList.addIngredient("FLOUR", 3.0);

    // Simulate deleting a non-existent ingredient
    istringstream input("NONEXISTENT\n");
    cin.rdbuf(input.rdbuf());

    testing::internal::CaptureStdout();
    groceryList.deleteIngredient();
    string output = testing::internal::GetCapturedStdout();

    // Ensure correct error message
    EXPECT_TRUE(output.find("Ingredient 'NONEXISTENT' not found in grocery list.") != string::npos);

    // Ensure grocery list is unchanged
    EXPECT_TRUE(groceryList.checkExist("FLOUR"));
}
