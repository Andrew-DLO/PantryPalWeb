#include <iostream>
#include "../header/mainMenu.h"
#include "../header/inventory.h"
#include "../header/recipeScreen.h"  // Include recipe screen
#include "../header/groceryList.h"

using namespace std;

namespace inventory { void run(Inventory* inv);}  
namespace recipe { void run(Inventory* inv); }
namespace grocerylist { void run(Inventory* inv); }

int mainMenu(Inventory* inv, RecipeScreen* recipeScreen, GroceryList* gl) {  // ✅ Accept RecipeScreen*

    int choice = 0;
    while (choice != 4) {
        cout << "\n===== Pantry Pal Main Menu =====" << endl;
        cout << "1. Inventory" << endl;
        cout << "2. Recipes" << endl;
        cout << "3. Grocery List" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a number between 1 and 4." << endl;
            continue;
        }

        if (choice == 1) inventory::run(inv);
        else if (choice == 2) recipeScreen->run();  //Use the existing recipeScreen pointer
        else if (choice == 3) gl->run();
        else if (choice == 4) {
            cout << "📌 Saving data before exit...\n";
            inv->saveToFile("inventoryList.txt");
            recipeScreen->saveToFile("recipeList.txt");
            gl->saveToFile("groceryList.txt");
            cout << "Exiting Pantry Pal. Goodbye!" << endl;
        }
        else cout << "Invalid choice. Please enter a number between 1 and 4." << endl;
    }

    return 0;
}
