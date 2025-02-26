#include "../header/inventory.h"
#include <iostream>

void Inventory::deleteIngredient(const string& name) {
    for (auto it = ingredients.begin(); it != ingredients.end(); ++it) {
        if (it->getName() == name) {
            ingredients.erase(it);
            cout << "Ingredient '" << name << "' deleted successfully." << endl;
            return;
        }
    }
    cout << "Ingredient '" << name << "' not found." << endl;
}

