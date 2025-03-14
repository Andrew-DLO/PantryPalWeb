#include <gtest/gtest.h>
#include "../header/ingredient.h"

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

TEST(IngredientTests, Display) {
    string name = "Milk";
    int quantity = 2;
    string expirationInput = "02/25/2026";
    tm expirationDate = Ingredient::userTimeInput(expirationInput);

    Ingredient ingredient(name, quantity, expirationDate);

    testing::internal::CaptureStdout();
    ingredient.display();
    string output = testing::internal::GetCapturedStdout();

    string expectedOutput = "Ingredient: Milk\n"
                            "Quantity: 2\n"
                            "Expiration Date: 2026-02-25\n"
                            "Expired: No\n";

    EXPECT_TRUE(output.find("Ingredient: Milk") != string::npos);
    EXPECT_TRUE(output.find("Quantity: 2") != string::npos);
    EXPECT_TRUE(output.find("Expiration Date: 2026-02-25") != string::npos);
    EXPECT_TRUE(output.find("Expired: No") != string::npos);
}

TEST(IngredientTests, ExpiringSoonFunction) {
    string name = "Cheese";
    int quantity = 1;
    string soonToExpireDateStr = "03/20/2025"; // Assuming today is 03/13/2025 (within a week)
    tm soonToExpireDate = Ingredient::userTimeInput(soonToExpireDateStr);

    Ingredient soonExpiringIngredient(name, quantity, soonToExpireDate);

    string futureDateStr = "04/10/2027";
    tm futureDate = Ingredient::userTimeInput(futureDateStr);

    Ingredient notExpiringSoonIngredient(name, quantity, futureDate);

    EXPECT_TRUE(soonExpiringIngredient.ExpiringSoon()); // Should be expiring soon
    EXPECT_FALSE(notExpiringSoonIngredient.ExpiringSoon()); // Should NOT be expiring soon
}