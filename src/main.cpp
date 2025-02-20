#include <iostream>
#include "inventory.cpp"
#include "recipe.cpp"
#include "groceryList.cpp"

using namespace std;

int main() {
    int choice = 0;
    
    // Display welcome message
    cout << "\n===== Welcome to Pantry Pal! =====" << endl;
    cout << "This program is meant to help:" << endl;
    cout << "- Manage a household kitchen inventory," << endl;
    cout << "- assisting with recipe preparation by creating, editing and checking current inventory," << endl;
    cout << "- and simplifying grocery shopping for items that are needed to make recipes" << endl;
    cout << "\nPantry Pal is compiled of an Inventory, Recipe, and Grocery List." << endl;
    cout << "\nPlease select from the following options to access the Inventory, Recipe or Grocery List screen:" << endl;
    
    while (choice != 4) {
        // Display main menu
        cout << "\n===== Pantry Pal Main Menu =====" << endl;
        cout << "1. Inventory" << endl;
        cout << "2. Recipes" << endl;
        cout << "3. Grocery List" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        
        // Validate input
        if (cin.fail()) {
            cin.clear(); // Clear error flag
            cin.ignore(10000, '\n'); // Discard invalid input
            cout << "Invalid input. Please enter a number between 1 and 4." << endl;
            continue;
        }
        
        // Route to the appropriate screen
        if (choice == 1) InventoryScreen::run();
        else if (choice == 2) RecipeScreen::run();
        else if (choice == 3) GroceryListScreen::run();
        else if (choice == 4) cout << "Exiting Pantry Pal. Goodbye!" << endl;
        else cout << "Invalid choice. Please enter a number between 1 and 4." << endl;
    }
    
    return 0;
}
