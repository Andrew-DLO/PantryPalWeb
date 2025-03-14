#define TESTING  // Define TESTING before including anything

#include <gtest/gtest.h>
#include <sstream>
#include "../header/mainMenu.h"
#include "../header/inventory.h"
#include "../header/recipeScreen.h"
#include "../header/groceryList.h"
#include <fstream>

// Setup test environment
class InventoryTest : public ::testing::Test {
protected:
    Inventory inventory;
};

class RecipeLoadAndSave : public ::testing::Test {
protected:
    Inventory inventory;
    RecipeScreen recipeScreen;
    
    RecipeLoadAndSave() : recipeScreen(inventory) {}
};

class GroceryListNavigationTest : public ::testing::Test {
protected:
    Inventory inventory;
    GroceryList groceryList;

    GroceryListNavigationTest() : groceryList(&inventory) {}

    void simulateUserInput(const std::string& input) {
        static std::istringstream inputStream;  
        inputStream.str(""); // Clear previous buffer
        inputStream.clear(); // Reset stream state
        inputStream.str(input); // Set new input
        std::cin.rdbuf(inputStream.rdbuf());
    }
};
class MainNavigationTest : public ::testing::Test {
    protected:
        Inventory* inventory;
        RecipeScreen* recipeScreen;
        GroceryList* groceryList;
        std::streambuf* originalCin;  // Store original cin
    
        MainNavigationTest() {
            inventory = new Inventory();  
            recipeScreen = new RecipeScreen(*inventory);
            groceryList = new GroceryList(inventory);
        }
    
        void SetUp() override {
            originalCin = std::cin.rdbuf();  // Save std::cin
        }
    
        void TearDown() override {
            std::cin.rdbuf(originalCin);  // Restore std::cin after test
        }
    
        void simulateUserInput(const std::string& input) {
            static std::istringstream inputStream;  
            inputStream.str(""); // Clear previous buffer
            inputStream.clear(); // Reset stream state
            inputStream.str(input); // Set new input
            std::cin.rdbuf(inputStream.rdbuf());
        }
    
        ~MainNavigationTest() override {
            delete inventory;
            delete recipeScreen;
            delete groceryList;
        }
    };

// **Test: Navigates to Inventory and Returns**
TEST_F(MainNavigationTest, NavigatesToInventory) {
    simulateUserInput("1\n5\n4\n");  // 1 = Inventory, 5 = Return, 4 = Exit
    ASSERT_NO_THROW(mainMenu(inventory, recipeScreen, groceryList));
}

TEST_F(MainNavigationTest, NavigatesToRecipe) {
    simulateUserInput("2\n6\n4\n");  // 2 = Enter Recipe Screen, 6 = Return, 4 = Exit
    ASSERT_NO_THROW(mainMenu(inventory, recipeScreen, groceryList));
}

TEST_F(MainNavigationTest, NavigatesToGroceryList) {
    simulateUserInput("3\n7\n4\n");  // 3 = Enter Grocery List, 7 = Return, 4 = Exit
    ASSERT_NO_THROW(mainMenu(inventory, recipeScreen, groceryList));
}

TEST_F(MainNavigationTest, ExitsProgram) {
    simulateUserInput("4\n");  // Select Exit
    ASSERT_NO_THROW(mainMenu(inventory, recipeScreen, groceryList));
}

TEST_F(InventoryTest, SaveAndLoadInventory) {
    inventory.addIngredient(Ingredient("SUGAR", 5, Ingredient::userTimeInput("03/10/2025")));
    inventory.addIngredient(Ingredient("FLOUR", 2, Ingredient::userTimeInput("03/15/2025")));

    // Save inventory to file
    inventory.saveToFile("test_inventory.txt");

    // Load inventory from file
    ASSERT_NO_THROW(inventory.loadFromFile("test_inventory.txt"));
}

// Test Recipe Save/Load
TEST_F(RecipeLoadAndSave, SaveAndLoadRecipeList) {
    // Store original cin buffer
    std::streambuf* origCin = std::cin.rdbuf();

    // Simulate adding a recipe
    std::istringstream input1("Pancakes\n");
    std::cin.rdbuf(input1.rdbuf());
    recipeScreen.addRecipe();

    // Simulate editing the recipe to add an ingredient
    std::istringstream input2("PANCAKES\nY\nSUGAR\n2\nN\n");
    std::cin.rdbuf(input2.rdbuf());
    recipeScreen.editRecipe();

    // Simulate editing again to add another ingredient
    std::istringstream input3("PANCAKES\n1\nFLOUR\n1\nN\n");
    std::cin.rdbuf(input3.rdbuf());
    recipeScreen.editRecipe();

    // Restore cin to prevent conflicts
    std::cin.rdbuf(origCin);

    // Save recipe list
    recipeScreen.saveToFile("test_recipes.txt");

    // Debug: Check if the file is written correctly
    std::ifstream testFile("test_recipes.txt");
    std::string fileContents((std::istreambuf_iterator<char>(testFile)), std::istreambuf_iterator<char>());
    testFile.close();

    std::cout << "Saved Recipe File Contents:\n" << fileContents << std::endl;

    // Load recipe list and check for errors
    ASSERT_NO_THROW(recipeScreen.loadFromFile("test_recipes.txt"));
}


// Test Grocery List Save/Load
TEST_F(GroceryListNavigationTest, SaveAndLoadGroceryList) {
    // Simulate user input for adding ingredients
    simulateUserInput("SUGAR\n2\n");

    // Add ingredient
    groceryList.addIngredient();

    // Save grocery list
    groceryList.saveToFile("test_grocery.txt");

    // Load grocery list
    ASSERT_NO_THROW(groceryList.loadFromFile("test_grocery.txt"));
}



// Run Tests
int main(int argc, char **argv) {  // Fixed `char **argv`
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}