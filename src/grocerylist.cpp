#include "groceryList.h"
#include <iostream>
#include <iomanip>
#include <ctime>
#include <limits>

void GroceryList::addIngredient() {
    string name;
    int qty;
    
    // Ask the user for the ingredient name and quantity to add
    cout << "Enter the name of the ingredient you want to add: ";
    cin >> name;
    cout << "Enter the quantity: ";
    cin >> qty;

    // Add the ingredient to the grocery list
    groceryItems.emplace_back(name, qty); // Assuming `Ingredient` class has a constructor that takes a name and quantity.
    cout << name << " has been added to the grocery list with quantity " << qty << "." << endl;
}

void GroceryList::deleteIngredient() {
    string name;
    // Ask the user for the ingredient name to delete
    cout << "Enter the name of the ingredient you want to delete: ";
    cin >> name;

    // Loop through the groceryItems vector to find the ingredient
    for (auto it = groceryItems.begin(); it != groceryItems.end(); ++it) {
        if (it->getName() == name) {
            groceryItems.erase(it); // Remove the ingredient from the vector
            cout << name << " has been removed from the grocery list." << endl;
            return;
        }
    }
    cout << name << " not found in the grocery list." << endl; // Ingredient not found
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
    cout << "===== Grocery List Screen =====" << endl;
    cout << endl;

    gl->displayGroceryList();
    cout << endl;
    gl->displayMenu();

    while (true) {
        cin >> choice;

        if (choice == 1) {
            cout << "Adding ingredient..." << endl;
            cout << endl;
            gl->addIngredient();
            cout << endl;
            gl->displayMenu();
            continue;
        } else if (choice == 2) {
            cout << "Deleting ingredient..." << endl;
            cout << endl;
            gl->deleteIngredient();
            cout << endl;
            gl->displayMenu();
            continue;
        // } else if (choice == 3) {
        //     string name;
        //     int newQty;
        //     cout << "Enter ingredient name to edit: ";
        //     cin >> name;
        //     cout << "Enter new quantity: ";
        //     cin >> newQty;
        //     gl->editIngredient(name, newQty);
        //     cout << endl;
        //     gl->displayMenu();
        //     continue;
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

