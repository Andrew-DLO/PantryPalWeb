#include "../header/inventory.h"
#include "../header/mainMenu.h"

#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <sstream>

using namespace std;

namespace inventory {
    vector<Ingredient> inventoryList;

    void displayInventory() {
        if (inventoryList.empty()) {
            cout << "Inventory is empty" << endl;
            return;
        }

        cout << "Current Inventory: ";
    }

    void addIngredient() {

    }
    
    void editIngredient() {

    }
    
    void deleteIngredient() {

    }

    void run() {
        int choice = 0;
        while (choice != 5) {

        }
    }
};

