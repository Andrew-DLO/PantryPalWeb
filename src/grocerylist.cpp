#include "groceryList.h"

void GroceryList::addIngredient(const string& name, int qty) {
    groceryItems.emplace_back(name, qty);
    cout << name << " added to grocery list with quantity: " << qty << endl;
}

void GroceryList::displayGroceryList() const {
    cout << "Grocery List:" << endl;
    for (const auto& ingredient : groceryItems) {
        cout << "- " << ingredient.getName() << ": " << ingredient.getQuantity() << endl;
    }
}

void GroceryList::run(GroceryList* gl) {
    int choice = 0;  // Initialize choice to enter the loop

    while (choice != 6) {  // Loop will continue until option 6 is selected
        displayGroceryList();
        cout << "\nSelect an option: \n";
        cout << "1. Add Ingredient \n";
        cout << "2. Delete Ingredient \n";
        cout << "3. Edit Ingredient \n";
        cout << "4. Purchase Ingredient \n";
        cout << "5. Purchase All \n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        
        cin >> choice;
        
        string name;
        int qty;

        if (choice == 1) {
            cout << "Enter ingredient name: ";
            cin >> name;
            cout << "Enter quantity: ";
            cin >> qty;
            addIngredient(name, qty);
        } 
        else if (choice == 2) {
            cout << "Enter ingredient name to delete: ";
            cin >> name;
            // Call deleteIngredient(name) if implemented
        }
        else if (choice == 3) {
            cout << "Enter ingredient name to edit: ";
            cin >> name;
            cout << "Enter new quantity: ";
            cin >> qty;
            // Call editIngredient(name, qty) if implemented
        }
        else if (choice == 4) {
            cout << "Enter ingredient name to purchase: ";
            cin >> name;
            // Call purchaseIngredient(name) if implemented
        }
        else if (choice == 5) {
            // Call purchaseAll() if implemented
        }
        else if (choice == 6) {
            cout << "Exiting Grocery List..." << endl;
        } 
        else {
            cout << "Invalid option. Please try again." << endl;
        }
    }
}

