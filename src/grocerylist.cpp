#include "groceryList.h"
#include <iostream>
#include <iomanip>
#include <ctime>
#include <limits>
#include <algorithm>

void GroceryList::addIngredient(const string& name, int qty) {
    groceryItems.emplace_back(name, qty);
    cout << name << " has been added to the grocery list with quantity " << qty << "." << endl;
}

void GroceryList::deleteIngredient(const string& name) {
    auto it = find_if(groceryItems.begin(), groceryItems.end(), [&name](const Ingredient& ingredient) {
        return ingredient.getName() == name;
    });

    if (it != groceryItems.end()) {
        groceryItems.erase(it); // Remove the ingredient from the vector
        cout << name << " has been removed from the grocery list." << endl;
    } else {
        cout << name << " not found in the grocery list." << endl;
    }
}

void GroceryList::editIngredient(const string& name, int newQty) {
    auto it = find_if(groceryItems.begin(), groceryItems.end(), [&name](const Ingredient& ingredient) {
        return ingredient.getName() == name;
    });

    if (it != groceryItems.end()) {
        it->setQuantity(newQty); // Update the quantity
        cout << name << " quantity has been updated to " << newQty << "." << endl;
    } else {
        cout << "Ingredient " << name << " not found in the grocery list." << endl;
    }
}


void GroceryList::displayGroceryList() const {
    if (groceryItems.empty()) {
        cout << "Grocery List is empty." << endl;
        return;
    }

    // Display screen header
    cout << "----------------------------------------------" << endl;
    cout << "--                                          --" << endl;
    cout << "--              GROCERY LIST                --" << endl;
    cout << "--                                          --" << endl;
    cout << "----------------------------------------------" << endl;

    cout << "Current Grocery List: " << endl;
    cout << "----------------------------------------------" << endl;
    cout << "| " << setw(12) << left << "Ingredient" << " | " << setw(8) << left << "Quantity" << " | " << endl;
    cout << "|--------------|----------|" << endl;
    
    for (const auto& ingredient : groceryItems) {
        cout << "| " << setw(12) << left << ingredient.getName() << " | " << setw(8) << left << ingredient.getQuantity() << " | " << endl;
    }
    cout << "----------------------------------------------" << endl;
    cout << endl;
}

void GroceryList::displayMenu() {
    cout << "Please select an option: " << endl;
    cout << "1. Add Ingredient" << endl;
    cout << "2. Delete Ingredient" << endl;
    cout << "3. Edit Ingredient" << endl;
    cout << "4. Display Grocery List" << endl;
    cout << "5. Purchase Ingredient" << endl;
    cout << "6. Purchase All" << endl;
    cout << "7. Return to Main Menu" << endl;
    cout << endl;
    cout << "Enter your choice: ";
}

void GroceryList::run(GroceryList* gl) {
    int choice = 0;
    string name;
    int qty;

    cout << "===== Grocery List Screen =====" << endl;
    cout << endl;

    gl->displayGroceryList();
    cout << endl;
    gl->displayMenu();

    while (true) {
        cin >> choice;

        if (choice == 1) {
            cout << "Enter the name of the ingredient you want to add: ";
            cin >> name;
            cout << "Enter the quantity: ";
            cin >> qty;
            gl->addIngredient(name, qty);
            gl->displayMenu();
        } else if (choice == 2) {
            cout << "Enter the name of the ingredient you want to delete: ";
            cin >> name;
            gl->deleteIngredient(name);
            gl->displayMenu();
        } else if (choice == 3) {
            string name;
            int newQty;
            cout << "Enter ingredient name to edit: ";
            cin >> name;
            cout << "Enter new quantity: ";
            cin >> newQty;
            gl->editIngredient(name, newQty);
            cout << endl;
            gl->displayMenu();
        // } else if (choice == 4) {
        //     cout << "Displaying grocery list..." << endl;
        //     cout << endl;
        //     gl->displayGroceryList();
        //     gl->displayMenu();
        //     continue;
        // } else if (choice == 5) {
        //     string name;
        //     cout << "Enter ingredient name to purchase: ";
        //     cin >> name;
        //     gl->purchaseIngredient(name);
        //     cout << endl;
        //     gl->displayMenu();
        //     continue;
        // } else if (choice == 6) {
        //     gl->purchaseAll();
        //     cout << endl;
        //     gl->displayMenu();
        //     continue;
        } else if (choice == 7) {
            cout << "Returning to Main Menu..." << endl;
            return;
        } else {
            cout << "Invalid choice. Please enter a number between 1 and 7." << endl;
        }
    }
}

