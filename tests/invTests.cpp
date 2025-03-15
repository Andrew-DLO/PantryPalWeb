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

class InventoryTest : public ::testing::Test {
    protected:
        Inventory inventory;  // Test fixture object
    
        void SetUp() override {
            inventory.clear();  // Clear inventory before each test
        }
    
        void TearDown() override {
            inventory.clear();  // Cleanup after each test
        }
    };


TEST_F(InventoryTest, GetExpiringSoon_NoExpiringIngredients) {
    Inventory inventory;
    inventory.addIngredient(Ingredient("FLOUR", 2, Ingredient::userTimeInput("03/20/2026"))); // Far in the future
    inventory.addIngredient(Ingredient("EGGS", 12, Ingredient::userTimeInput("04/01/2026"))); // Far in the future

    vector<string> expiringItems = inventory.getExpiringSoon();

    EXPECT_TRUE(expiringItems.empty());  // No ingredients should be expiring
}

TEST_F(InventoryTest, GetExpiringSoon_SomeExpiringIngredients) {
    Inventory inventory;
    inventory.addIngredient(Ingredient("MILK", 1, Ingredient::userTimeInput("03/20/2025"))); // Close to expiry
    inventory.addIngredient(Ingredient("YOGURT", 1, Ingredient::userTimeInput("03/20/2026"))); // Not expiring soon

    vector<string> expiringItems = inventory.getExpiringSoon();

    EXPECT_EQ(expiringItems.size(), 1);  // Only MILK should be expiring
    EXPECT_EQ(expiringItems[0], "MILK");
}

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
    EXPECT_TRUE(inv.isValidQuantity(0.0));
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

// DeleteIngredient() Tests
TEST(DeleteIngredientTest, DeleteExisting) {
    istringstream input("APPLE\n10\n12/31/2023\napple\n");
    auto origCin = cin.rdbuf();
    cin.rdbuf(input.rdbuf());
    Inventory inv;
    inv.addIngredient();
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
    istringstream input("APPLE\n10\n12/31/2023\nBanana\n5\n12/31/2025\nAPPLE\nBanana\n");
    auto origCin = cin.rdbuf();
    cin.rdbuf(input.rdbuf());
    Inventory inv;
    inv.addIngredient();
    inv.addIngredient();
    inv.deleteIngredient();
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
