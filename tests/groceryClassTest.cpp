// #include <gtest/gtest.h>
// #include <iostream>
// #include <vector>
// #include "groceryList.h"
// #include "ingredient.h"
// #include <assert.h>
// using namespace std;

// // Test for adding an ingredient to the grocery list
// TEST(GroceryListTest, AddIngredient) {
//     GroceryList groceryList(nullptr);  // Pass nullptr for inventory

//     groceryList.addIngredient("Sugar", 5);

//     // Ensure the ingredient is added
//     ASSERT_EQ(groceryList.groceryItems.size(), 1);
//     ASSERT_EQ(groceryList.groceryItems[0].getName(), "Sugar");
//     ASSERT_EQ(groceryList.groceryItems[0].getQuantity(), 5);
// }

// // Test for deleting an ingredient from the grocery list
// TEST(GroceryListTest, DeleteIngredient) {
//     GroceryList groceryList(nullptr);

//     groceryList.addIngredient("Sugar", 5);
//     groceryList.deleteIngredient("Sugar");

//     // Ensure the ingredient is deleted
//     ASSERT_EQ(groceryList.groceryItems.size(), 0);
// }

// // Test for editing an ingredient's quantity
// TEST(GroceryListTest, EditIngredient) {
//     GroceryList groceryList(nullptr);

//     groceryList.addIngredient("Sugar", 5);
//     groceryList.editIngredient("Sugar", 10);

//     // Ensure the quantity is updated
//     ASSERT_EQ(groceryList.groceryItems[0].getQuantity(), 10);
// }

// // Test for editing an ingredient that doesn't exist
// TEST(GroceryListTest, EditIngredientNotFound) {
//     GroceryList groceryList(nullptr);

//     groceryList.addIngredient("Sugar", 5);
//     groceryList.editIngredient("Salt", 10);

//     // Ensure the original ingredient's quantity is not modified
//     ASSERT_EQ(groceryList.groceryItems[0].getQuantity(), 5);
// }

// // Test for displaying the grocery list (indirect testing)
// TEST(GroceryListTest, DisplayGroceryList) {
//     GroceryList groceryList(nullptr);

//     groceryList.addIngredient("Sugar", 5);
//     groceryList.addIngredient("Salt", 2);

//     // Check that the groceryItems size is correct
//     ASSERT_EQ(groceryList.groceryItems.size(), 2);
//     ASSERT_EQ(groceryList.groceryItems[0].getName(), "Sugar");
//     ASSERT_EQ(groceryList.groceryItems[1].getName(), "Salt");
// }

// // Test for running the grocery list screen (no crash)
// TEST(GroceryListTest, Run) {
//     GroceryList groceryList(nullptr);

//     groceryList.addIngredient("Sugar", 5);
//     groceryList.addIngredient("Salt", 2);

//     // The run method interacts with user input, but we can test that it does not crash
//     // We can't fully simulate user input in this test, but we can check that it does not crash.
//     ASSERT_NO_THROW(groceryList.run(&groceryList));
// }

// // Test for deleting an ingredient that doesn't exist
// TEST(GroceryListTest, DeleteIngredientNotFound) {
//     GroceryList groceryList(nullptr);

//     groceryList.addIngredient("Sugar", 5);
//     groceryList.deleteIngredient("Salt");

//     // Ensure the original ingredient is still there
//     ASSERT_EQ(groceryList.groceryItems.size(), 1);
//     ASSERT_EQ(groceryList.groceryItems[0].getName(), "Sugar");
// }
