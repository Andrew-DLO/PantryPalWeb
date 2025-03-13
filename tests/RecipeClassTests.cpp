#include <gtest/gtest.h>
#include "../header/recipe.h"
#include "../header/ingredient.h"
#include "../header/inventory.h"

using namespace std;

class RecipeTest : public ::testing::Test {
protected:
    Recipe recipe;
    Inventory inventory;

    void SetUp() override {
        inventory.clear();  // Reset inventory before each test
        recipe = Recipe();  // Reset recipe before each test
    
        inventory.addIngredient(Ingredient("SUGAR", 5, Ingredient::userTimeInput("03/10/2025")));
        inventory.addIngredient(Ingredient("FLOUR", 2, Ingredient::userTimeInput("03/15/2025")));
        inventory.addIngredient(Ingredient("EGGS", 12, Ingredient::userTimeInput("03/20/2025")));
    }
    
    void TearDown() override {
        inventory.clear();
    }
    
    // function to simulate cin
    void simulateUserInput(const string& input) {
        static istringstream inputStream;  
        inputStream.str(input);
        inputStream.clear();
        cin.rdbuf(inputStream.rdbuf());
    }   
};

// **Add ingredient to recipe from inventory**
TEST_F(RecipeTest, AddIngredientToRecipeWithMockInput) {
    // SUGAR 5
    simulateUserInput("SUGAR\n5\n");

    recipe.addIngredientToRecipe(inventory);

    // Check if ingredient was added
    ASSERT_EQ(recipe.getRecipeSize(), 1);
    ASSERT_EQ(recipe.getIngredientAt(0).getName(), "SUGAR");
    ASSERT_EQ(recipe.getIngredientAt(0).getQuantity(), 5);
}

// **Add ingredient to recipe not in inventory**
TEST_F(RecipeTest, AddNonExistingIngredient) {
    // NONEXISTING N
    simulateUserInput("NONEXISTING\nN\n");

    recipe.addIngredientToRecipe(inventory);

    // The recipe should still be empty
    ASSERT_EQ(recipe.getRecipeSize(), 0);
}

// **Update an ingredient in recipe**
TEST_F(RecipeTest, UpdateIngredientInRecipe) {
    // add an ingredient
    simulateUserInput("SUGAR\n5\n");
    recipe.addIngredientToRecipe(inventory);

    // updating its quantity to 10
    simulateUserInput("SUGAR\nN\nY\n10\n");
    recipe.updateIngredientInRecipe();

    ASSERT_EQ(recipe.getIngredientAt(0).getQuantity(), 10);
}

// **Attempt to update non-existing ingredient**
TEST_F(RecipeTest, UpdateNonExistingIngredient) {
    simulateUserInput("NONEXISTING\nN\n");

    recipe.updateIngredientInRecipe();

    // Recipe should remain empty
    ASSERT_EQ(recipe.getRecipeSize(), 0);
}

// **Delete ingredient from recipe**
TEST_F(RecipeTest, DeleteIngredientInRecipe) {
    // Add an ingredient
    simulateUserInput("SUGAR\n5\n");
    recipe.addIngredientToRecipe(inventory);

    // Delete the ingredient
    simulateUserInput("SUGAR\nN\n");
    recipe.deleteIngredientInRecipe();

    // Check if deleted
    ASSERT_EQ(recipe.getRecipeSize(), 0);
}

// **Attempt to delete non-existing ingredient**
TEST_F(RecipeTest, DeleteNonExistingIngredient) {
    simulateUserInput("NONEXISTING\nN\n");

    recipe.deleteIngredientInRecipe();

    // Ensure recipe remains empty
    ASSERT_EQ(recipe.getRecipeSize(), 0);
}

// **Attempt to delete ingredient when recipe is empty**
TEST_F(RecipeTest, DeleteIngredientWhenRecipeIsEmpty) {
    testing::internal::CaptureStdout();
    recipe.deleteIngredientInRecipe();
    string output = testing::internal::GetCapturedStdout();

    // Expected message when trying to delete from empty recipe
    EXPECT_TRUE(output.find("Recipe is empty, cannot delete") != string::npos);
}

// **Attempt to update ingredient when recipe is empty**
TEST_F(RecipeTest, UpdateIngredientWhenRecipeIsEmpty) {
    testing::internal::CaptureStdout();
    recipe.updateIngredientInRecipe();
    string output = testing::internal::GetCapturedStdout();

    // Expected message when trying to update in empty recipe
    EXPECT_TRUE(output.find("Recipe is empty, cannot update any ingredients.") != string::npos);
}