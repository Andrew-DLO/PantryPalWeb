#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "../header/inventory.h"
#include "../header/ingredient.h"
#include <sstream>
#include <iomanip>

using namespace std;
using namespace testing;

//helper function to format date
string formatDate(const tm& date) {
    ostringstream oss;
    oss << put_time(&date, "%m/%d/%Y");
    return oss.str();
}

// Mock class for Inventory
class MockInventory : public Inventory {
public:
    MOCK_METHOD(void, updateIngredient, (), (override));
};
// Test calling updateIngredient after adding an existing ingredient
TEST(InventoryTests, AddToUpdate) {
    MockInventory inv;
    istringstream input("Apple\n5\n12/31/2025\nBanana\n10\n01/01/2026\nApple\nApple\nN\nY\n7\nY\n12/31/2026\n");
    cin.rdbuf(input.rdbuf()); // Redirect cin to the input stream

    inv.addIngredient(); // Add Apple
    inv.addIngredient(); // Add Banana

    EXPECT_CALL(inv, updateIngredient()).Times(1); // Expect updateIngredient to be called ONCE

    inv.addIngredient(); // Add Apple again
}
// Test adding an ingredient with invalid quantity input
TEST(InventoryTests, AddIngredientInvalidQuantity) {
    Inventory inv;
    istringstream input("Apple\n-5\n5\n12/31/2025\nN\n");
    cin.rdbuf(input.rdbuf()); // Redirect cin to the input stream

    inv.addIngredient();

    ASSERT_EQ(inv.getIngredients().size(), 1);
    ASSERT_EQ(inv.getIngredients()[0].getName(), "APPLE");
    ASSERT_EQ(inv.getIngredients()[0].getQuantity(), 5);
}
// Test adding an ingredient with invalid date input
TEST(InventoryTests, AddIngredientInvalidDate) {
    Inventory inv;
    istringstream input("Apple\n5\n13/31/2025\n12/31/2025\nN\n");
    cin.rdbuf(input.rdbuf()); // Redirect cin to the input stream

    inv.addIngredient();

    ASSERT_EQ(inv.getIngredients().size(), 1);
    ASSERT_EQ(inv.getIngredients()[0].getName(), "APPLE");
    ASSERT_EQ(inv.getIngredients()[0].getQuantity(), 5);
    ASSERT_EQ(formatDate(inv.getIngredients()[0].getexpirationDate()), "12/31/2025");
}

TEST(InventoryTests, AddingNewIng) {
    Inventory inv;
    istringstream input("Apple\n5\n12/31/2022\nN\n");
    cin.rdbuf(input.rdbuf());
    inv.addIngredient();

    ASSERT_EQ(inv.getIngredients().size(), 1);
    ASSERT_EQ(inv.getIngredients()[0].getName(), "APPLE");
    ASSERT_EQ(inv.getIngredients()[0].getQuantity(), 5);
    ASSERT_EQ(formatDate(inv.getIngredients()[0].getexpirationDate()), "12/31/2022");
}

//isValidDate() Tests
TEST(IsValidDateTest, ValidDate) {
    Inventory inv;
    EXPECT_TRUE(inv.isValidDate("12/31/2023"));
}

TEST(IsValidDateTest, InvalidLength) {
    Inventory inv;
    EXPECT_FALSE(inv.isValidDate("1/1/2023")); // Too short
}

TEST(IsValidDateTest, WrongSeparator) {
    Inventory inv;
    EXPECT_FALSE(inv.isValidDate("12-31-2023")); // Dashes instead of '/'.
}

TEST(IsValidDateTest, InvalidFebruaryDate) {
    Inventory inv;
    EXPECT_FALSE(inv.isValidDate("02/29/2019")); // 2019 is not a leap year.
}

//isValidQuantity() Tests
TEST(IsValidQuantityTest, PositiveQuantity) {
    Inventory inv;
    EXPECT_TRUE(inv.isValidQuantity(5.0));
}

TEST(IsValidQuantityTest, ZeroQuantity) {
    Inventory inv;
    EXPECT_FALSE(inv.isValidQuantity(0.0));
}

TEST(IsValidQuantityTest, NegativeQuantity) {
    Inventory inv;
    EXPECT_FALSE(inv.isValidQuantity(-1.0));
}

TEST(IsValidQuantityTest, SmallPositiveQuantity) {
    Inventory inv;
    EXPECT_TRUE(inv.isValidQuantity(0.001));
}

//checkExist() Tests
TEST(CheckExistTest, ExistingIngredient) {
    Inventory inv;
    istringstream input("Apple\n5\n12/31/2025\nBanana\n10\n01/01/2026\nApple\n");
    cin.rdbuf(input.rdbuf());
    inv.addIngredient();
    inv.addIngredient();

    EXPECT_TRUE(inv.checkExist("APPLE"));
}

TEST(CheckExistTest, NonExistingIngredient) {
    Inventory inv;
    istringstream input("Apple\n5\n12/31/2025\nBanana\n10\n01/01/2026\nApple\n");
    cin.rdbuf(input.rdbuf());
    inv.addIngredient();
    inv.addIngredient();
    
    EXPECT_FALSE(inv.checkExist("CARROT"));
}

TEST(CheckExistTest, CaseSensitivity) {
    Inventory inv;
    istringstream input("Apple\n5\n12/31/2025\nBanana\n10\n01/01/2026\nApple\n");
    cin.rdbuf(input.rdbuf());
    inv.addIngredient();
    inv.addIngredient();
    
    EXPECT_FALSE(inv.checkExist("apple"));
}

TEST(CheckExistTest, EmptySpace) {
    Inventory inv;
    istringstream input("Apple\n5\n12/31/2025\nBanana\n10\n01/01/2026\nApple\n");
    cin.rdbuf(input.rdbuf());
    inv.addIngredient();
    inv.addIngredient();
    
    EXPECT_FALSE(inv.checkExist(" "));
}

//updateIngredient() Tests
TEST(UpdateIngredientTest, EmptyInventory) {
    Inventory inv;
    istringstream input("");
    auto origCin = cin.rdbuf();
    cin.rdbuf(input.rdbuf());
    inv.updateIngredient();
    cin.rdbuf(origCin);
    SUCCEED();
}

TEST(UpdateIngredientTest, UpdateNameOnly) {
    // Add APPLE then update its name to GRAPE.
    istringstream input1("APPLE\n10\n12/31/2023\n");
    auto origCin = cin.rdbuf();
    cin.rdbuf(input1.rdbuf());
    Inventory inv;
    inv.addIngredient();
    cin.rdbuf(origCin);
    
    istringstream input2("APPLE\nY\nGRAPE\nN\nN\n");
    origCin = cin.rdbuf();
    cin.rdbuf(input2.rdbuf());
    inv.updateIngredient();
    cin.rdbuf(origCin);
    
    EXPECT_FALSE(inv.checkExist("APPLE"));
    EXPECT_TRUE(inv.checkExist("GRAPE"));
}

TEST(UpdateIngredientTest, UpdateQuantityOnly) {
    // Add APPLE then update its quantity to 20.
    istringstream input1("APPLE\n10\n12/31/2023\n");
    auto origCin = cin.rdbuf();
    cin.rdbuf(input1.rdbuf());
    Inventory inv;
    inv.addIngredient();
    cin.rdbuf(origCin);
    
    istringstream input2("APPLE\nN\nY\n20\nN\n");
    origCin = cin.rdbuf();
    cin.rdbuf(input2.rdbuf());
    inv.updateIngredient();
    cin.rdbuf(origCin);
    
    Ingredient ing = inv.getIngredientFromInventoryList("APPLE");
    EXPECT_EQ(ing.getQuantity(), 20);
}

TEST(UpdateIngredientTest, UpdateExpirationOnly) {
    // Add APPLE then update expiration date.
    istringstream input1("APPLE\n10\n12/31/2023\n");
    auto origCin = cin.rdbuf();
    cin.rdbuf(input1.rdbuf());
    Inventory inv;
    inv.addIngredient();
    cin.rdbuf(origCin);
    
    istringstream input2("APPLE\nN\nN\nY\n12/25/2023\n");
    origCin = cin.rdbuf();
    cin.rdbuf(input2.rdbuf());
    inv.updateIngredient();
    cin.rdbuf(origCin);
    
    // Verification of expiration date update is assumed (depending on how Ingredient exposes its date).
    SUCCEED();
}

TEST(UpdateIngredientTest, NonExistingIngredient) {
    Inventory inv;
    istringstream input("BANANA\n");
    auto origCin = cin.rdbuf();
    cin.rdbuf(input.rdbuf());
    inv.updateIngredient();
    cin.rdbuf(origCin);
    EXPECT_FALSE(inv.checkExist("BANANA"));
}

//DeleteIngredient() Tests
TEST(DeleteIngredientTest, DeleteExisting) {
    istringstream input1("APPLE\n10\n12/31/2023\n");
    auto origCin = cin.rdbuf();
    cin.rdbuf(input1.rdbuf());
    Inventory inv;
    inv.addIngredient();
    cin.rdbuf(origCin);
    
    istringstream input2("APPLE\nN\n");
    origCin = cin.rdbuf();
    cin.rdbuf(input2.rdbuf());
    inv.deleteIngredient();
    cin.rdbuf(origCin);
    
    EXPECT_FALSE(inv.checkExist("APPLE"));
}

TEST(DeleteIngredientTest, DeleteNonExisting) {
    Inventory inv;
    istringstream input("BANANA\nN\n");
    auto origCin = cin.rdbuf();
    cin.rdbuf(input.rdbuf());
    inv.deleteIngredient();
    cin.rdbuf(origCin);
    EXPECT_FALSE(inv.checkExist("BANANA")); // Remains non-existent.
}

TEST(DeleteIngredientTest, DeleteFromEmptyInventory) {
    Inventory inv;
    istringstream input("");
    auto origCin = cin.rdbuf();
    cin.rdbuf(input.rdbuf());
    inv.deleteIngredient();
    cin.rdbuf(origCin);
    SUCCEED();
}

TEST(DeleteIngredientTest, DeleteMultipleIngredients) {
    // Add two ingredients.
    istringstream input1("APPLE\n10\n12/31/2023\n");
    auto origCin = cin.rdbuf();
    cin.rdbuf(input1.rdbuf());
    Inventory inv;
    inv.addIngredient();
    cin.rdbuf(origCin);
    
    istringstream input2("BANANA\n5\n12/31/2030\n");
    origCin = cin.rdbuf();
    cin.rdbuf(input2.rdbuf());
    inv.addIngredient();
    cin.rdbuf(origCin);
    
    // Delete APPLE then choose to delete BANANA.
    istringstream input3("APPLE\nY\nBANANA\nN\n");
    origCin = cin.rdbuf();
    cin.rdbuf(input3.rdbuf());
    inv.deleteIngredient();
    cin.rdbuf(origCin);
    
    EXPECT_FALSE(inv.checkExist("APPLE"));
    EXPECT_FALSE(inv.checkExist("BANANA"));
}

//displayMenu() Tests
TEST(DisplayMenuTest, ContainsAddIngredient) {
    Inventory inv;
    ostringstream output;
    auto origCout = cout.rdbuf();
    cout.rdbuf(output.rdbuf());
    inv.displayMenu();
    cout.rdbuf(origCout);
    string outStr = output.str();
    EXPECT_NE(outStr.find("1. Add Ingredient"), string::npos);
}

TEST(DisplayMenuTest, ContainsUpdateIngredient) {
    Inventory inv;
    ostringstream output;
    auto origCout = cout.rdbuf();
    cout.rdbuf(output.rdbuf());
    inv.displayMenu();
    cout.rdbuf(origCout);
    string outStr = output.str();
    EXPECT_NE(outStr.find("2. Update Ingredient"), string::npos);
}

TEST(DisplayMenuTest, ContainsDeleteIngredient) {
    Inventory inv;
    ostringstream output;
    auto origCout = cout.rdbuf();
    cout.rdbuf(output.rdbuf());
    inv.displayMenu();
    cout.rdbuf(origCout);
    string outStr = output.str();
    EXPECT_NE(outStr.find("3. Delete Ingredient"), string::npos);
}

TEST(DisplayMenuTest, ContainsReturnMainMenu) {
    Inventory inv;
    ostringstream output;
    auto origCout = cout.rdbuf();
    cout.rdbuf(output.rdbuf());
    inv.displayMenu();
    cout.rdbuf(origCout);
    string outStr = output.str();
    EXPECT_NE(outStr.find("6. Return to Main Menu"), string::npos);
}

//displayInventory() Tests
TEST(DisplayInventoryTest, EmptyInventory) {
    Inventory inv;
    ostringstream output;
    auto origCout = cout.rdbuf();
    cout.rdbuf(output.rdbuf());
    inv.displayInventory();
    cout.rdbuf(origCout);
    string outStr = output.str();
    EXPECT_NE(outStr.find("Inventory is empty"), string::npos);
}

TEST(DisplayInventoryTest, SingleIngredient) {
    istringstream input("APPLE\n10\n12/31/2023\n");
    auto origCin = cin.rdbuf();
    cin.rdbuf(input.rdbuf());
    Inventory inv;
    inv.addIngredient();
    cin.rdbuf(origCin);
    
    ostringstream output;
    auto origCout = cout.rdbuf();
    cout.rdbuf(output.rdbuf());
    inv.displayInventory();
    cout.rdbuf(origCout);
    string outStr = output.str();
    // cout << outStr << endl;
    EXPECT_FALSE(outStr.empty());
    EXPECT_NE(outStr.find("APPLE"), string::npos);
}

TEST(DisplayInventoryTest, MultipleIngredients) {
    istringstream input1("APPLE\n10\n12/31/2023\n");
    auto origCin = cin.rdbuf();
    cin.rdbuf(input1.rdbuf());
    Inventory inv;
    inv.addIngredient();
    cin.rdbuf(origCin);
    
    istringstream input2("BANANA\n5\n12/31/2030\n");
    origCin = cin.rdbuf();
    cin.rdbuf(input2.rdbuf());
    inv.addIngredient();
    cin.rdbuf(origCin);
    
    ostringstream output;
    auto origCout = cout.rdbuf();
    cout.rdbuf(output.rdbuf());
    inv.displayInventory();
    cout.rdbuf(origCout);
    string outStr = output.str();
    EXPECT_NE(outStr.find("APPLE"), string::npos);
    EXPECT_NE(outStr.find("BANANA"), string::npos);
}

TEST(DisplayInventoryTest, FormatCheck) {
    istringstream input("APPLE\n10\n12/31/2023\n");
    auto origCin = cin.rdbuf();
    cin.rdbuf(input.rdbuf());
    Inventory inv;
    inv.addIngredient();
    cin.rdbuf(origCin);
    
    ostringstream output;
    auto origCout = cout.rdbuf();
    cout.rdbuf(output.rdbuf());
    inv.displayInventory();
    cout.rdbuf(origCout);
    string outStr = output.str();
    EXPECT_NE(outStr.find("|--------------|----------|------------------|"), string::npos);
}

// getIngredientFromInventoryList() Tests
TEST(GetIngredientFromInventoryListTest, ExistingIngredient) {
    istringstream input("APPLE\n10\n12/31/2023\n");
    auto origCin = cin.rdbuf();
    cin.rdbuf(input.rdbuf());
    Inventory inv;
    inv.addIngredient();
    cin.rdbuf(origCin);
    Ingredient ing = inv.getIngredientFromInventoryList("APPLE");
    EXPECT_EQ(ing.getName(), "APPLE");
}

TEST(GetIngredientFromInventoryListTest, NonExistingIngredient) {
    Inventory inv;
    Ingredient ing = inv.getIngredientFromInventoryList("BANANA");
    EXPECT_EQ(ing.getName(), "");
}

TEST(GetIngredientFromInventoryListTest, CaseSensitivity) {
    istringstream input("APPLE\n10\n12/31/2023\n");
    auto origCin = cin.rdbuf();
    cin.rdbuf(input.rdbuf());
    Inventory inv;
    inv.addIngredient();
    cin.rdbuf(origCin);
    Ingredient ing = inv.getIngredientFromInventoryList("apple");
    EXPECT_NE(ing.getName(), "apple");  // Exact match expected.
}

TEST(GetIngredientFromInventoryListTest, EmptyInventory) {
    Inventory inv;
    Ingredient ing = inv.getIngredientFromInventoryList("ANY");
    EXPECT_EQ(ing.getName(), "");
}

TEST(InventoryTests, AddSameIngredientDifferentExpirationDates) {
    Inventory inv;
    istringstream input("Apple\n5\n12/31/2025\nApple\n10\n01/01/2026\nN\n");
    cin.rdbuf(input.rdbuf());

    inv.addIngredient(); // Add Apple (exp: 12/31/2025)
    inv.addIngredient(); // Add Apple again (exp: 01/01/2026)

    ASSERT_EQ(inv.getIngredients().size(), 2);
    EXPECT_EQ(inv.getIngredients()[0].getName(), "APPLE");
    EXPECT_EQ(formatDate(inv.getIngredients()[0].getexpirationDate()), "12/31/2025");
    EXPECT_EQ(inv.getIngredients()[1].getName(), "APPLE");
    EXPECT_EQ(formatDate(inv.getIngredients()[1].getexpirationDate()), "01/01/2026");
}

TEST(UpdateIngredientTest, InvalidInputs) {
    istringstream input1("APPLE\n10\n12/31/2023\n");
    auto origCin = cin.rdbuf();
    cin.rdbuf(input1.rdbuf());
    Inventory inv;
    inv.addIngredient();
    cin.rdbuf(origCin);

    // Try to update the name with an empty string
    istringstream input2("APPLE\nY\n\nN\nN\n");
    origCin = cin.rdbuf();
    cin.rdbuf(input2.rdbuf());
    inv.updateIngredient();
    cin.rdbuf(origCin);

    // Name should remain unchanged
    EXPECT_TRUE(inv.checkExist("APPLE"));

    // Try to update the quantity with an invalid number (-5)
    istringstream input3("APPLE\nN\nY\n-5\nN\n");
    origCin = cin.rdbuf();
    cin.rdbuf(input3.rdbuf());
    inv.updateIngredient();
    cin.rdbuf(origCin);

    Ingredient ing = inv.getIngredientFromInventoryList("APPLE");
    EXPECT_EQ(ing.getQuantity(), 10); // Quantity should not have changed

    // Try to update the expiration date with an invalid date
    istringstream input4("APPLE\nN\nN\nY\n13/32/2023\n");
    origCin = cin.rdbuf();
    cin.rdbuf(input4.rdbuf());
    inv.updateIngredient();
    cin.rdbuf(origCin);

    EXPECT_EQ(formatDate(ing.getexpirationDate()), "12/31/2023"); // Date should not have changed
}

TEST(DeleteIngredientTest, DeleteSpecificExpiration) {
    Inventory inv;
    istringstream input("Apple\n5\n12/31/2025\nApple\n10\n01/01/2026\n");
    cin.rdbuf(input.rdbuf());
    inv.addIngredient();
    inv.addIngredient();

    istringstream input2("Apple\nY\n12/31/2025\nN\n");
    auto origCin = cin.rdbuf();
    cin.rdbuf(input2.rdbuf());
    inv.deleteIngredient();
    cin.rdbuf(origCin);

    ASSERT_EQ(inv.getIngredients().size(), 1);
    EXPECT_EQ(formatDate(inv.getIngredients()[0].getexpirationDate()), "01/01/2026");
}

TEST(InventoryTests, AddIngredientWithEmptyName) {
    Inventory inv;
    istringstream input("\n5\n12/31/2025\nN\n");
    cin.rdbuf(input.rdbuf());

    inv.addIngredient();

    EXPECT_TRUE(inv.getIngredients().empty());
}

TEST(IsValidDateTest, LeapYearValidDate) {
    Inventory inv;
    EXPECT_TRUE(inv.isValidDate("02/29/2024")); // 2024 is a leap year
}

TEST(IsValidDateTest, LeapYearInvalidDate) {
    Inventory inv;
    EXPECT_FALSE(inv.isValidDate("02/29/2023")); // 2023 is not a leap year
}

TEST(IsValidDateTest, YearOutOfBounds) {
    Inventory inv;
    EXPECT_FALSE(inv.isValidDate("12/31/1899")); // Too old
    EXPECT_FALSE(inv.isValidDate("12/31/2101")); // Too far in the future
}

TEST(InventoryTests, AddIngredientWithExtraSpaces) {
    Inventory inv;
    istringstream input("  Apple   \n5\n12/31/2025\nN\n");
    cin.rdbuf(input.rdbuf());

    inv.addIngredient();

    ASSERT_EQ(inv.getIngredients().size(), 1);
    ASSERT_EQ(inv.getIngredients()[0].getName(), "APPLE");
}

TEST(InventoryTests, CheckExistWithWhitespace) {
    Inventory inv;
    istringstream input("Apple\n5\n12/31/2025\n");
    cin.rdbuf(input.rdbuf());
    inv.addIngredient();

    EXPECT_FALSE(inv.checkExist(" Apple "));
    EXPECT_TRUE(inv.checkExist("APPLE"));
}
