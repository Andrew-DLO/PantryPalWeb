#include <gtest/gtest.h>
#include "../header/recipe.h"
#include "../header/ingredient.h"
#include "../header/inventory.h"
#include "../header/recipeScreen.h"

using namespace std;

class RecipeScreenTest : public ::testing::Test {
    protected:
        Inventory inventory;
        RecipeScreen recipeScreen;
    
        RecipeScreenTest() : recipeScreen(inventory) {}
    
        void SetUp() override {
            // load inventory with ingredients
            inventory.addIngredient(Ingredient("SUGAR", 5, Ingredient::userTimeInput("03/10/2025")));
            inventory.addIngredient(Ingredient("FLOUR", 2, Ingredient::userTimeInput("03/15/2025")));
            inventory.addIngredient(Ingredient("EGGS", 12, Ingredient::userTimeInput("03/20/2025")));
        }
    
        // function to simulate cin
        void simulateUserInput(const string& input) {
            static istringstream inputStream;  
            inputStream.str(input);
            inputStream.clear();
            cin.rdbuf(inputStream.rdbuf());
        }    
};


class CookTest : public ::testing::Test {
    protected:
        Inventory inventory;
        RecipeScreen recipeScreen;
        GroceryList groceryList;
    
        CookTest() : recipeScreen(inventory), groceryList(&inventory) {}  // ✅ Properly initialize objects
    
        void SetUp() override {
            // ✅ Manually clear inventory (since `clearInventory()` does not exist)
            while (!inventory.getIngredients().empty()) {
                inventory.deleteIngredient();
            }
        }
};               

// **Adding a recipe**
TEST_F(RecipeScreenTest, AddRecipe) {
    simulateUserInput("Pancakes\n");

    recipeScreen.addRecipe();

    // Check if the recipe was added
    ASSERT_EQ(recipeScreen.getRecipeListSize(), 1);
    ASSERT_EQ(recipeScreen.getRecipeAt(0).getName(), "PANCAKES");
}

// **Adding a duplicate recipe**
TEST_F(RecipeScreenTest, AddDuplicateRecipe) {
    // Add "Pancakes" first
    simulateUserInput("Pancakes\n");
    recipeScreen.addRecipe();

    // Add "Pancakes" again
    testing::internal::CaptureStdout();
    simulateUserInput("Pancakes\n");
    recipeScreen.addRecipe();
    string output = testing::internal::GetCapturedStdout();

    // Check if duplicate message appears
    EXPECT_TRUE(output.find("Recipe 'PANCAKES' already exists.") != string::npos);

    // Ensure only one instance of the recipe exists
    ASSERT_EQ(recipeScreen.getRecipeListSize(), 1);
}

// **Editing a recipe**
TEST_F(RecipeScreenTest, EditRecipe) {
    simulateUserInput("Pancakes\n");
    recipeScreen.addRecipe();

    // Edit the recipe and add ingredient to it
    simulateUserInput("PANCAKES\nY\nSUGAR\n5\n");
    recipeScreen.editRecipe();

    // Check if ingredient was added
    ASSERT_EQ(recipeScreen.getRecipeAt(0).getRecipeSize(), 1);
    ASSERT_EQ(recipeScreen.getRecipeAt(0).getIngredientAt(0).getName(), "SUGAR");
    ASSERT_EQ(recipeScreen.getRecipeAt(0).getIngredientAt(0).getQuantity(), 5);
}

// **Editing a non-existing recipe**
TEST_F(RecipeScreenTest, EditNonExistingRecipe) {
    simulateUserInput("Pancakes\n");
    recipeScreen.addRecipe();

    testing::internal::CaptureStdout();
    simulateUserInput("NONEXISTENT\n");
    recipeScreen.editRecipe();
    string output = testing::internal::GetCapturedStdout();

    // Ensure the correct error message is displayed
    EXPECT_TRUE(output.find("Recipe 'NONEXISTENT' not found.") != string::npos);
}

// **Deleting a recipe**
TEST_F(RecipeScreenTest, DeleteRecipe) {
    // Add new recipe
    simulateUserInput("Pancakes\n");
    recipeScreen.addRecipe();

    // Delete recipe
    simulateUserInput("PANCAKES\n");
    recipeScreen.deleteRecipe();

    // Ensure the recipe list is empty after deletion
    ASSERT_EQ(recipeScreen.getRecipeListSize(), 0);
}

// **Deleting a non-existing recipe**
TEST_F(RecipeScreenTest, DeleteNonExistingRecipe) {
    simulateUserInput("Pancakes\n");
    recipeScreen.addRecipe();

    testing::internal::CaptureStdout();
    simulateUserInput("NONEXISTENT\n");
    recipeScreen.deleteRecipe();
    string output = testing::internal::GetCapturedStdout();

    // Ensure the correct error message is displayed
    EXPECT_TRUE(output.find("Recipe 'NONEXISTENT' not found.") != string::npos);
}

// **Displaying recipes when empty**
TEST_F(RecipeScreenTest, DisplayRecipesWhenEmpty) {
    testing::internal::CaptureStdout();
    recipeScreen.displayRecipes();
    string output = testing::internal::GetCapturedStdout();

    // Ensure the correct message appears
    EXPECT_TRUE(output.find("No recipes available.") != string::npos);
}

// **Displaying recipes when recipes exist**
TEST_F(RecipeScreenTest, DisplayRecipesWhenNotEmpty) {
    // Add new recipe
    simulateUserInput("Pancakes\n");
    recipeScreen.addRecipe();

    testing::internal::CaptureStdout();
    recipeScreen.displayRecipes();
    string output = testing::internal::GetCapturedStdout();

    // Ensure the recipe name appears in the output
    EXPECT_TRUE(output.find("Recipe: PANCAKES") != string::npos);
}

TEST_F(CookTest, CookRecipeSuccessfully) {
    // ✅ Step 1: Ensure Ingredients Exist in Inventory Before Cooking
    inventory.addIngredient(Ingredient("SUGAR", 5, Ingredient::userTimeInput("03/15/2025")));
    inventory.addIngredient(Ingredient("FLOUR", 2, Ingredient::userTimeInput("03/20/2025")));
    inventory.addIngredient(Ingredient("EGGS", 12, Ingredient::userTimeInput("03/25/2025")));

    // ✅ Step 2: Create Recipe "PANCAKES"
    std::istringstream input1("Pancakes\n");
    std::cin.rdbuf(input1.rdbuf());
    recipeScreen.addRecipe();

    // ✅ Step 3: Edit Recipe - Adding Ingredients One by One
    std::istringstream input2("PANCAKES\nY\nSUGAR\n2\nN\n");
    std::cin.rdbuf(input2.rdbuf());
    recipeScreen.editRecipe();

    std::istringstream input3("PANCAKES\n1\nFLOUR\n1\nN\n");
    std::cin.rdbuf(input3.rdbuf());
    recipeScreen.editRecipe();

    std::istringstream input4("PANCAKES\n1\nEGGS\n3\nN\n");
    std::cin.rdbuf(input4.rdbuf());
    recipeScreen.editRecipe();

    // ✅ Step 4: Simulate user typing "PANCAKES" when prompted by cook()
    std::istringstream input5("PANCAKES\n");
    std::cin.rdbuf(input5.rdbuf());

    // ✅ Step 5: Call `cook()` and Capture Output
    testing::internal::CaptureStdout();
    recipeScreen.cook(inventory, groceryList);
    string output = testing::internal::GetCapturedStdout();

    // ✅ Debugging Output
    std::cout << "==== DEBUG: Captured Output ====\n" << output << "\n===============================\n";

    // ✅ Step 6: Validate Output Messages
    EXPECT_TRUE(output.find("\nSuccessfully cooked PANCAKES! Ingredients have been updated in inventory.\n") != string::npos)
        << "Success message not found!";

    // ✅ Step 7: Ensure Inventory Was Updated Correctly
    const Ingredient& sugar = inventory.getIngredientFromInventoryList("SUGAR");
    const Ingredient& flour = inventory.getIngredientFromInventoryList("FLOUR");
    const Ingredient& eggs = inventory.getIngredientFromInventoryList("EGGS");

    ASSERT_EQ(sugar.getQuantity(), 3) << "SUGAR quantity incorrect after cooking!";
    ASSERT_EQ(flour.getQuantity(), 1) << "FLOUR quantity incorrect after cooking!";
    ASSERT_EQ(eggs.getQuantity(), 9) << "EGGS quantity incorrect after cooking!";
}

// **Test: Cooking a Recipe With Missing Ingredients**
TEST_F(CookTest, CookRecipeWithMissingIngredients) {
    // ✅ Step 1: Ensure Inventory Starts Empty
    inventory.addIngredient(Ingredient("SUGAR", 0, Ingredient::userTimeInput("06/06/2026")));
    inventory.addIngredient(Ingredient("BUTTER", 0, Ingredient::userTimeInput("06/06/2026")));

    // ✅ Step 2: Create Recipe "CAKE"
    std::istringstream input1("Cake\n");
    std::cin.rdbuf(input1.rdbuf());
    recipeScreen.addRecipe();

    // ✅ Step 3: Edit Recipe - Adding Ingredients One by One
    std::istringstream input2("CAKE\nY\nSUGAR\n1\nN\n");
    std::cin.rdbuf(input2.rdbuf());
    recipeScreen.editRecipe();

    std::istringstream input3("CAKE\n1\nBUTTER\n1\nN\n");
    std::cin.rdbuf(input3.rdbuf());
    recipeScreen.editRecipe();

    // ✅ Step 4: Simulate user typing "CAKE" when prompted by cook()
    std::istringstream input4("CAKE\n");
    std::cin.rdbuf(input4.rdbuf());

    // ✅ Step 5: Call `cook()` and Capture Output
    testing::internal::CaptureStdout();
    recipeScreen.cook(inventory, groceryList);
    string output = testing::internal::GetCapturedStdout();

    // ✅ Step 6: Validate Output Messages
    EXPECT_TRUE(output.find("Not enough SUGAR: Need 1, but only have 0") != string::npos);
    EXPECT_TRUE(output.find("Not enough BUTTER: Need 1, but only have 0") != string::npos);
    EXPECT_TRUE(output.find("\nCannot cook CAKE due to missing/expired ingredients.\n") != string::npos);
    EXPECT_TRUE(output.find("Added to grocery list: SUGAR (Need 1)\n") != string::npos);
    EXPECT_TRUE(output.find("Added to grocery list: BUTTER (Need 1)\n") != string::npos);
    EXPECT_TRUE(output.find("\nPlease purchase the missing items before cooking.\n") != string::npos);

    // ✅ Step 7: Ensure Missing Ingredients Were Added to Grocery List
    ASSERT_TRUE(groceryList.checkExist("SUGAR"));
    ASSERT_TRUE(groceryList.checkExist("BUTTER"));
}

// **Test: Cooking a Recipe With Expired Ingredients**
TEST_F(CookTest, CookRecipeWithExpiredIngredients) {
    // ✅ Step 1: Ensure Expired Ingredient Exists in Inventory
    inventory.addIngredient(Ingredient("MILK", 1, Ingredient::userTimeInput("03/01/2023"))); // Expired
    inventory.addIngredient(Ingredient("SUGAR", 2, Ingredient::userTimeInput("06/06/2026"))); // Valid

    // ✅ Step 2: Create Recipe "COFFEE"
    std::istringstream input1("Coffee\n");
    std::cin.rdbuf(input1.rdbuf());
    recipeScreen.addRecipe();

    // ✅ Step 3: Edit Recipe - Adding Ingredients (SUGAR & MILK)
    std::istringstream input2("COFFEE\nY\nSUGAR\n1\nN\n");
    std::cin.rdbuf(input2.rdbuf());
    recipeScreen.editRecipe();

    std::istringstream input3("COFFEE\n1\nMILK\n1\nN\n");
    std::cin.rdbuf(input3.rdbuf());
    recipeScreen.editRecipe();

    // ✅ Step 4: Simulate user input for cooking "COFFEE"
    std::istringstream input4("COFFEE\n");
    std::cin.rdbuf(input4.rdbuf());

    // ✅ Step 5: Call `cook()` and Capture Output
    testing::internal::CaptureStdout();
    recipeScreen.cook(inventory, groceryList);
    string output = testing::internal::GetCapturedStdout();

    // ✅ Debugging Output
    std::cout << "==== DEBUG: Captured Output ====\n" << output << "\n===============================\n";

    // ✅ Step 6: Validate Output Messages
    EXPECT_TRUE(output.find("Expired ingredient: MILK (cannot use it)") != string::npos)
        << "Expired ingredient message for MILK not found!";

    EXPECT_TRUE(output.find("\nCannot cook COFFEE due to missing/expired ingredients.\n") != string::npos)
        << "Expected failure message for missing/expired ingredients not found!";

    EXPECT_TRUE(output.find("Added to grocery list: MILK (Need 1)\n") != string::npos)
        << "MILK was not added to the grocery list!";

    EXPECT_TRUE(output.find("\nPlease purchase the missing items before cooking.\n") != string::npos)
        << "Expected purchase message missing!";

    // ✅ Step 7: Ensure Expired Ingredient Was Added to Grocery List
    ASSERT_TRUE(groceryList.checkExist("MILK")) << "MILK should be in grocery list but was not found!";
}
