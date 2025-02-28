#include "../header/recipe.h"
#include "../header/ingredient.h"
#include "../header/inventory.h"
#include <iostream>

using namespace std;

void Recipe::displayExpiringItems(const Inventory& inv) const {
    vector<string> expiringItems;

    //Use getIngredients() instead of accessing `inventory` directly
    for (const Ingredient& item : inv.getIngredients()) {  
        if (item.ExpiringSoon()) {
            expiringItems.push_back(item.getName());
        }
    }

    if (expiringItems.empty()) {
        cout << "No ingredients are expiring within the next week.\n";
        return;
    }

    cout << "\n⚠️  WARNING: The following ingredients will expire within the next week! ⚠️\n";
    cout << "---------------------------------------------------\n";

    for (const string& item : expiringItems) {
        cout << "🔹 " << item << endl;
    }

    cout << "---------------------------------------------------\n";
    cout << "Consider using or replacing these ingredients soon!\n\n";
}