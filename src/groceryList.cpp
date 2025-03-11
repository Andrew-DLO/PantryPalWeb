#include "../header/groceryList.h"
#include <iostream>
#include <iomanip>
#include <ctime>
#include <limits>
#include <algorithm>

bool GroceryList::checkExist(const string& name) const { //DONE
    for (int i = 0; i < inventory.size(); i++) {
        if (inventory[i].getName() == name) {
            return true;
        }
    }
    return false;
}

bool GroceryList::isValidQuantity(const double& quantity) const { //DONE
    
    
    if (quantity < 0) {
        return false;
    }

    return true;

}

void GroceryList::addIngredient() {
    cout << "Enter the name of the ingredient you would like to add (singular): ";
    string name;
    cin >> name;

    for (int i = 0; i < name.length(); i++) {
        name[i] = toupper(name[i]);
    }
    
    if (checkExist(name)) {
        cout << "Ingredient (" << name << ") already exists in grocery list - Editing instead..." << endl;
        editIngredient();
        return;
    }

    double quantity;
    while (true) {
        cout << "Enter the quantity of the ingredient you would like to add: ";
        cin >> quantity;
        if (cin.fail() || !isValidQuantity(quantity)) {
            cin.clear(); // clear the error state
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discard invalid input
            cout << "Invalid input. Please enter a positive number greater than 0." << endl;
        } else {
            break;
        }
    }
    
    groceryItems.push_back(Ingredient(name, quantity, 00/00/0000));
    cout << name << " has been added to the grocery list with quantity " << quantity << "." << endl;

}

// void GroceryList::deleteIngredient() {

//     if (groceryItems.size() == 0) {
//         cout << "Grocery List is empty, cannot delete any ingredients." << endl;
//         return;
//     }

//     auto it = find_if(groceryItems.begin(), groceryItems.end(), [&name](const Ingredient& ingredient) {
//         return ingredient.getName() == name;
//     });

//     if (it != groceryItems.end()) {
//         groceryItems.erase(it); // Remove the ingredient from the vector
//         cout << name << " has been removed from the grocery list." << endl;
//     } else {
//         cout << name << " not found in the grocery list." << endl;
//     }
//     cout << endl;
// }

void GroceryList::editIngredient() {
    auto it = find_if(groceryItems.begin(), groceryItems.end(), [&name](const Ingredient& ingredient) {
        groceryItems.getName() == name;
    });

    if (it != groceryItems.end()) {
        it->setQuantity(newQty); // Update the quantity
        cout << name << " quantity has been updated to " << newQty << "." << endl;
    } else {
        cout << "Ingredient " << name << " not found in the grocery list." << endl;
    }

    cout << endl;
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
    cout << "2. Edit Ingredient" << endl;
    cout << "3. Delete Ingredient" << endl;
    cout << "4. Display Grocery List" << endl;
    cout << "5. Purchase Ingredient" << endl;
    cout << "6. Purchase All" << endl;
    cout << "7. Return to Main Menu" << endl;
    cout << endl;
    cout << "Enter your choice: ";
}

void GroceryList::purchaseIngredient() {

    for (int i = 0; i < name.length(); i++) {
        name[i] = toupper(name[i]);
    }
    
    for (int i = 0; i < groceryItems.size(); i++) {
        if (groceryItems[i].getName() == name) {
            cout << "Purchasing" << name << "..." << endl;
            inventory->addIngredient(name, groceryItems[i].getQuantity());
            deleteIngredient(name);
            break;
        }
        else {
            cout << "Ingredient not found in grocery list." << endl;
        }
    }
}

void GroceryList::run() {
    int choice = 0;

    cout << "===== Grocery List Screen =====" << endl;
    cout << endl;

    displayGroceryList();
    cout << endl;
    displayMenu();

    while (true) {
        cin >> choice;

        if (choice == 1) {
            cout << "Adding ingredient..." << endl;
            cout << endl;
            addIngredient();
            while (true) {
                cout << "Would you like to add another ingredient? (Y/N): ";
                string option = "Y";
                cin.ignore();
                getline(cin, option);
                if (cin.fail() || toupper(option[0]) != 'Y') {
                    break; // Exit the function if the input is not 'Y'
                } else {
                    addIngredient();
                }
            } 
            cout << endl;
            displayMenu();
            break;
        } else if (choice == 2) {
            cout << "Editing ingredient..." << endl;
            cout << endl;
            editIngredient();
            while (true) {
                cout << "Would you like to edit another ingredient in the grocery list? (Y/N): ";
                string option = "Y";
                cin.ignore();
                getline(cin, option);
                if (cin.fail() || toupper(option[0]) != 'Y') {
                    break; // Exit the function if the input is not 'Y'
                } 
                else {
                    editIngredient();
                }
            }
            cout << endl;
            displayMenu();
            break;
        } else if (choice == 3) {
            cout << "Deleting ingredient..." << endl;
            cout << endl;
            deleteIngredient();
            while (true) {
                cout << "Would you like to delete another ingredient in the inventory? (Y/N): ";
                string option = "Y";
                cin.ignore();
                getline(cin, option);
                if (cin.fail() || toupper(option[0]) != 'Y') {
                    break; // Exit the function if the input is not 'Y'
                } else {
                    deleteIngredient();
                }
            }
            cout << endl;
            displayMenu();
            break;
        } else if (choice == 4) {
            cout << "Displaying Grocery List..." << endl;
            cout << endl;
            displayGroceryList();
            displayMenu();
            continue;
        } else if (choice == 5) {
            cout << "Purchasing ingredient..." << endl;
            cout << endl;
            purchaseIngredient();
            while (true) {
                cout << "Would you like to purchase another ingredient from the grocery list? (Y/N): ";
                string option = "Y";
                cin.ignore();
                getline(cin, option);
                if (cin.fail() || toupper(option[0]) != 'Y') {
                    break; // Exit the function if the input is not 'Y'
                } else {
                    purchaseIngredient();
                }
            }
            cout << endl;
            displayMenu();
            break;
        } else if (choice == 6) {
            purchaseAll();
            cout << endl;
            displayMenu();
            continue;
        } else if (choice == 7) {
            cout << "Returning to Main Menu..." << endl;
            return;
        } else {
            cout << "Invalid choice. Please enter a number between 1 and 7." << endl;
        }
    }
}
