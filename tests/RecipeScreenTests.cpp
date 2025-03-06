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