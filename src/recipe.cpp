#include "../header/recipe.h"
#include "../header/inventory.h"
#include <iostream>

using namespace std;

namespace recipe {
    void displayExpiringItems() {
        vector<string> expiringItems = inventory::getExpiringSoon();

        if (!expiringItems.empty()) {
            cout << "⚠️  WARNING: The following ingredients are expiring within the next week! ⚠️\n";
            for (const string& item : expiringItems) {
                cout << "- " << item << endl;
            }
            cout << "---------------------------------------------\n";
        }
    }
}
