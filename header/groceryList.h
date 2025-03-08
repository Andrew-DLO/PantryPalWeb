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

    void addIngredient(const string& name, int qty);
    void deleteIngredient(const string& name);
    void editIngredient(const string& name, int newQty);
    void purchaseIngredient(const string& name);
    void purchaseAll();
    void displayGroceryList() const;
    void displayMenu();
    static void run(GroceryList* gl);
};

#endif // GROCERYLIST_H
