#ifndef GROCERYLIST_H
#define GROCERYLIST_H

#include <vector>
#include "ingredient.h"
#include "inventory.h"

using namespace std;

class GroceryList {
private:
    vector<Ingredient> groceryItems;
    Inventory* inventory;

public:
    GroceryList(Inventory* inv) : inventory(inv) {}
    const vector<Ingredient>& getGroceryItems() const { return groceryItems; } //for testing
    void addIngredient();
    // void deleteIngredient();
    void editIngredient();
    bool checkExist(const string& name) const;
    bool isValidQuantity(const double& quantity) const;
    void purchaseIngredient();
    void purchaseAll();
    void displayGroceryList() const;
    void displayMenu();
    void run();
};

#endif // GROCERYLIST_H