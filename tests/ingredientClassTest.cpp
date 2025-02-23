#include <gtest/gtest.h>
#include "../header/Ingredient.h"

// Ingredient constructor with expiration date
TEST(IngredientTests, ConstructorWithExpiration) {
    string name = "Milk";
    int quantity = 2;
    string expirationInput = "02/25/2025";
    tm expirationDate = Ingredient::userTimeInput(expirationInput);
    
    Ingredient ingredient(name, quantity, expirationDate);
    
    EXPECT_EQ(ingredient.getName(), "Milk");
    EXPECT_EQ(ingredient.getQuantity(), 2);
}

// Ingredient constructor without expiration date
TEST(IngredientTests, ConstructorWithoutExpiration) {
    Ingredient ingredient("Sugar", 5);
    
    EXPECT_EQ(ingredient.getName(), "Sugar");
    EXPECT_EQ(ingredient.getQuantity(), 5);
}

// Set and get functions
TEST(IngredientTests, SettersAndGetters) {
    Ingredient ingredient("Butter", 1);
    
    ingredient.setQuantity(3);
    EXPECT_EQ(ingredient.getQuantity(), 3);
    
    string newName = "Margarine";
    ingredient.setName(newName);
    EXPECT_EQ(ingredient.getName(), "Margarine");
}

// Test expiration date handling
TEST(IngredientTests, ExpirationCheck) {
    string name = "Eggs";
    int quantity = 12;
    string expiredDateStr = "01/01/2020";
    tm expiredDate = Ingredient::userTimeInput(expiredDateStr);
    
    Ingredient expiredIngredient(name, quantity, expiredDate);
    
    EXPECT_TRUE(expiredIngredient.isExpired());  // Should be expired
    
    string futureDateStr = "12/31/2030";
    tm futureDate = Ingredient::userTimeInput(futureDateStr);
    
    Ingredient freshIngredient(name, quantity, futureDate);
    
    EXPECT_FALSE(freshIngredient.isExpired());  // Should NOT be expired
}

// userTimeInput parsing
TEST(IngredientTests, TimeParsing) {
    string dateStr = "03/15/2024";
    tm parsedDate = Ingredient::userTimeInput(dateStr);
    
    EXPECT_EQ(parsedDate.tm_mon, 2);  // March is month 3, but tm_mon is 0-based
    EXPECT_EQ(parsedDate.tm_mday, 15);
    EXPECT_EQ(parsedDate.tm_year, 124);  // Years since 1900 (2024 - 1900)
}
