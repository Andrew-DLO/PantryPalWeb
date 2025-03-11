#include <gtest/gtest.h>
#include "../header/groceryList.h"
#include "../header/ingredient.h"
#include "../header/inventory.h"

class GroceryListTest : public ::testing::Test {
protected:
    Inventory inventory;
    GroceryList groceryList;

    GroceryListTest() : groceryList(&inventory) {}
};

TEST_F(GroceryListTest, AddIngredient) {
    groceryList.addIngredient("Sugar", 5);
    ASSERT_EQ(groceryList.getGroceryItems().size(), 1);
    ASSERT_EQ(groceryList.getGroceryItems()[0].getName(), "Sugar");
    ASSERT_EQ(groceryList.getGroceryItems()[0].getQuantity(), 5);
}

TEST_F(GroceryListTest, DeleteIngredient) {
    groceryList.addIngredient("Sugar", 5);
    groceryList.deleteIngredient("Sugar");
    ASSERT_EQ(groceryList.getGroceryItems().size(), 0);
}

TEST_F(GroceryListTest, EditIngredient) {
    groceryList.addIngredient("Sugar", 5);
    groceryList.editIngredient("Sugar", 10);
    ASSERT_EQ(groceryList.getGroceryItems()[0].getQuantity(), 10);
}

TEST_F(GroceryListTest, EditIngredientNotFound) {
    groceryList.addIngredient("Sugar", 5);
    groceryList.editIngredient("Salt", 10);
    ASSERT_EQ(groceryList.getGroceryItems()[0].getQuantity(), 5);
}

TEST_F(GroceryListTest, DisplayGroceryList) {
    groceryList.addIngredient("Sugar", 5);
    groceryList.addIngredient("Salt", 2);
    ASSERT_EQ(groceryList.getGroceryItems().size(), 2);
    ASSERT_EQ(groceryList.getGroceryItems()[0].getName(), "Sugar");
    ASSERT_EQ(groceryList.getGroceryItems()[1].getName(), "Salt");
}

TEST_F(GroceryListTest, Run) {
    ASSERT_NO_THROW(groceryList.run());
}