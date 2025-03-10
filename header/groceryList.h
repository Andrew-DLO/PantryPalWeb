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
    void addIngredient(const string& name, int qty);
    void deleteIngredient(const string& name);
    void editIngredient(const string& name, int newQty);
    void purchaseIngredient(const string& name);
    void purchaseAll();
    void displayGroceryList() const;
    void displayMenu();
    void run();
};

#endif // GROCERYLIST_H
