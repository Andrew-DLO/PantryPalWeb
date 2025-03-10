#include "../header/groceryList.h"
#include "../header/inventory.h"  // Include the header for Inventory class
#include <gtest/gtest.h>
#include <sstream>

using namespace std;

TEST(GroceryListTest, AddIngredient) {
    Inventory inv;  // Create an Inventory object
    GroceryList gl(&inv);  // Pass Inventory pointer to GroceryList constructor
    gl.addIngredient("Apple", 5);
    
    //check if ingredient has been added to the list
    ASSERT_EQ(gl.getGroceryItems().size(), 1);
    ASSERT_EQ(gl.getGroceryItems()[0].getName(), "Apple");
    ASSERT_EQ(gl.getGroceryItems()[0].getQuantity(), 5);
}

TEST(GroceryListTest, DeleteIngredient) {
    Inventory inv;  // Create an Inventory object
    GroceryList gl(&inv);  // Pass Inventory pointer to GroceryList constructor
    gl.addIngredient("Apple", 5);
    gl.addIngredient("Banana", 3);

    // Delete "Apple" from the list
    gl.deleteIngredient("Apple");
    
    //check if "Apple" is removed and "Banana" is still present
    ASSERT_EQ(gl.getGroceryItems().size(), 1);
    ASSERT_EQ(gl.getGroceryItems()[0].getName(), "Banana");
    
    //try to delete an ingredient that doesn't exist
    gl.deleteIngredient("Orange");
    // The size should still be 1, and no change should occur
    ASSERT_EQ(gl.getGroceryItems().size(), 1);
}

TEST(GroceryListTest, DisplayGroceryList) {
    Inventory inv;  //create an Inventory object
    GroceryList gl(&inv);  // Pass Inventory pointer to GroceryList constructor
    gl.addIngredient("Apple", 5);
    gl.addIngredient("Banana", 3);

    stringstream buffer;
    streambuf* old = cout.rdbuf(buffer.rdbuf());

    gl.displayGroceryList();
    
    //check if the output contains the expected ingredient names and quantities
    string output = buffer.str();
    ASSERT_NE(output.find("Apple"), string::npos);
    ASSERT_NE(output.find("Banana"), string::npos);
    ASSERT_NE(output.find("5"), string::npos);
    ASSERT_NE(output.find("3"), string::npos);

    //restore the original stream
    cout.rdbuf(old);
}
