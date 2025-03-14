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
    
        inventory.addIngredient(Ingredient("SUGAR", 5, Ingredient::userTimeInput("03/10/2026")));
        inventory.addIngredient(Ingredient("FLOUR", 2, Ingredient::userTimeInput("03/15/2026")));
        inventory.addIngredient(Ingredient("EGGS", 12, Ingredient::userTimeInput("03/20/2026")));
        inventory.addIngredient(Ingredient("YOGURT", 1, Ingredient::userTimeInput("03/20/2055")));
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

// **Create new recipe object with default constructor**
TEST_F(RecipeTest, CreateNewRecipeDefaultConstructor) {
    Recipe newRecipe;

    ASSERT_EQ(newRecipe.getName(), "");

    ASSERT_EQ(newRecipe.getRecipeSize(), 0);
}

// **Parameterized Constructor**
TEST_F(RecipeTest, CreateNewRecipeWithName) {
    Recipe newRecipe("Pancakes");

    ASSERT_EQ(newRecipe.getName(), "Pancakes");
    ASSERT_EQ(newRecipe.getRecipeSize(), 0);
}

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

// **addIngredientToRecipe using an Ingredient directly**
TEST_F(RecipeTest, AddIngredientToRecipeDirectly) {
    Ingredient butter("BUTTER", 3);
    recipe.addIngredientToRecipe(butter);

    ASSERT_EQ(recipe.getRecipeSize(), 1);
    ASSERT_EQ(recipe.getIngredientAt(0).getName(), "BUTTER");
    ASSERT_EQ(recipe.getIngredientAt(0).getQuantity(), 3);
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

// **getName() and setName()**
TEST_F(RecipeTest, SetAndGetRecipeName) {
    Recipe customRecipe;
    string newName = "Chocolate Cake";
    customRecipe.setName(newName);

    ASSERT_EQ(customRecipe.getName(), "Chocolate Cake");
}

// **getRecipeSize() when no ingredients added**
TEST_F(RecipeTest, GetRecipeSizeWhenEmpty) {
    ASSERT_EQ(recipe.getRecipeSize(), 0);
}

// **getRecipeSize() when ingredients are added**
TEST_F(RecipeTest, GetRecipeSizeWithIngredients) {
    recipe.addIngredientToRecipe(Ingredient("MILK", 2));
    recipe.addIngredientToRecipe(Ingredient("FLOUR", 4));

    ASSERT_EQ(recipe.getRecipeSize(), 2);
}

// **getIngredientAt()**
TEST_F(RecipeTest, GetIngredientAtValidIndex) {
    recipe.addIngredientToRecipe(Ingredient("MILK", 2));
    recipe.addIngredientToRecipe(Ingredient("FLOUR", 4));

    ASSERT_EQ(recipe.getIngredientAt(1).getName(), "FLOUR");
    ASSERT_EQ(recipe.getIngredientAt(1).getQuantity(), 4);
}

// **loadIngredientToRecipe**
TEST_F(RecipeTest, LoadIngredientToRecipe) {
    Ingredient salt("SALT", 1);
    recipe.loadIngredientToRecipe(salt);

    ASSERT_EQ(recipe.getRecipeSize(), 1);
    ASSERT_EQ(recipe.getIngredientAt(0).getName(), "SALT");
    ASSERT_EQ(recipe.getIngredientAt(0).getQuantity(), 1);
}

// **displayExpiringItems (mock stdout capture)**
TEST_F(RecipeTest, DisplayExpiringItems) {
    Ingredient nearExpiry("YOGURT", 1, Ingredient::userTimeInput("03/14/2025")); // Assuming this is near expiry
    inventory.addIngredient(nearExpiry);

    testing::internal::CaptureStdout();
    recipe.displayExpiringItems(inventory);
    string output = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(output.find("YOGURT") != string::npos);
}

// **displayExpiringItems with no expiring items**
TEST_F(RecipeTest, DisplayNonExpiringItems) {
    testing::internal::CaptureStdout();
    recipe.displayExpiringItems(inventory);
    string output = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(output.find("No ingredients are expiring ") != string::npos);
}

// **Invalid input for required quantity when adding ingredient**
TEST_F(RecipeTest, AddIngredientWithInvalidQuantityInput) {
    simulateUserInput("SUGAR\nINVALID\n5\n");

    recipe.addIngredientToRecipe(inventory);

    ASSERT_EQ(recipe.getRecipeSize(), 1);
    ASSERT_EQ(recipe.getIngredientAt(0).getQuantity(), 5);
}

// **Update ingredient in recipe - updating name**
TEST_F(RecipeTest, UpdateIngredientName) {
    simulateUserInput("SUGAR\n5\n");
    recipe.addIngredientToRecipe(inventory);

    simulateUserInput("SUGAR\nY\nSWEETENER\nN\n");

    recipe.updateIngredientInRecipe();

    ASSERT_EQ(recipe.getIngredientAt(0).getName(), "SWEETENER");
}

// **Recursive delete non-existing ingredient and retry**
TEST_F(RecipeTest, DeleteNonExistingIngredientAndRetry) {
    simulateUserInput("NONEXISTING\nY\nSUGAR\nN\n");

    recipe.deleteIngredientInRecipe();

    ASSERT_EQ(recipe.getRecipeSize(), 0);
}