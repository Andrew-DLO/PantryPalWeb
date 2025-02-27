#include "../header/inventory.h"
#include "../header/Ingredient.h"
#include <iostream>
#include <vector>

using namespace std;

namespace inventory {
    vector<Ingredient> ingredients; // define the ingredient list

    void deleteIngredient(const string& name) {
        for (auto it = ingredients.begin(); it != ingredients.end(); ++it) {
            if (it->getName() == name) {
                ingredients.erase(it);
                cout << "Ingredient '" << name << "' deleted successfully." << endl;
                return;
            }
        }
        cout << "Ingredient '" << name << "' not found." << endl;
    }
}

vector<string> inventory::getExpiringSoon() {
    vector<string> expiringItems;
    
    for (const auto& ingredient : ingredients) {
        if (ingredient.isExpiringSoon()) {
            expiringItems.push_back(ingredient.getName());
        }
    }

    return expiringItems;
}
