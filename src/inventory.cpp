#include "../header/inventory.h"
#include "../header/ingredient.h"
#include "../header/mainMenu.h"
#include "../header/groceryList.h"


#include <iostream>
#include <string>
#include <algorithm>
#include <limits>
#include <vector>
#include <iomanip>
#include <ctime>
#include <cctype>
#include <fstream>

using namespace std;

void Inventory::clear() {
    inventory.clear(); 
}

vector<string> Inventory::getExpiringSoon() {
   vector<string> expiringItems;
  
   for (const auto& ingredient : inventory) {
       if (ingredient.ExpiringSoon()) {
           expiringItems.push_back(ingredient.getName());
       }
   }
   return expiringItems;
}

bool Inventory::isValidDate(const string& date) const { //DONE
   if (date.length() != 10) {
       return false;
   }

   for (long unsigned int i = 0; i < date.length(); i++) {
       if (i == 2 || i == 5) {
           if (date[i] != '/') {
               return false;
           }
       }
       else {
           if (!isdigit(date[i])) return false;
       }
   }

   int month = stoi(date.substr(0, 2));
   int day = stoi(date.substr(3, 2));
   int year = stoi(date.substr(6, 4));

   if (month < 1 || month > 12 || day < 1 || day > 31) {
       return false;
   }

   if (month == 2) {
       bool isLeapYear = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
       if (isLeapYear && day > 29) {
           return false;
       }
       if (!isLeapYear && day > 28) {
           return false;
       }
   }

   if ((month == 4 || month == 6 || month == 9 || month == 11) && day > 30) {
       return false;
   }
   return true;
}

bool Inventory::isValidQuantity(const double& quantity) const { //DONE
   if (quantity < 0) {
       return false;
   }
   return true;
}

bool Inventory::checkExist(const string& name) const { //DONE
    for (long unsigned int i = 0; i < inventory.size(); i++) {
       if (inventory[i].getName() == name) {
           return true;
       }
   }
   return false;
}

void Inventory::addIngredient() {//DONE
   cout << "Enter the name of the ingredient you would like to add (singular): ";
   string name;
   getline(cin >> ws, name);

   for (long unsigned int i = 0; i < name.length(); i++) {
       name[i] = toupper(name[i]);
   }
  
   if (checkExist(name)) {
       cout << "Ingredient (" << name << ") already exists in inventory - Updating instead..." << endl;
       updateIngredient();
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
  
   string expirationInput;
   do {
       cout << "Enter the expiration date of the ingredient (mm/dd/yyyy): ";
       cin >> expirationInput;
       if (!isValidDate(expirationInput)) {
           cout << "Invalid date. Please try again." << endl;
       }
   } while (!isValidDate(expirationInput));

   tm expDate = Ingredient::userTimeInput(expirationInput);

   inventory.push_back(Ingredient(name, quantity, expDate));
   cout << "Ingredient (" << name << ") added to inventory." << endl;
}

void Inventory::addIngredient(const string& name, const double& quantity) {
    
    string expirationInput;
    while (true) {
        cout << "Enter the expiration date of " << name << " (mm/dd/yyyy): ";
        getline(cin >> ws, expirationInput);
        if (!isValidDate(expirationInput)) {
            cout << "Invalid date. Please try again." << endl;
        }
        else {
            break;
        }
    }

    tm expDate = Ingredient::userTimeInput(expirationInput);
    
    if (checkExist(name)) {
        cout << "Ingredient (" << name << ") already exists in inventory - Updating quantity instead..." << endl;
        for (long unsigned int i = 0; i < inventory.size(); i++) {
            if (inventory[i].getName() == name) {
                inventory[i].setQuantity(inventory[i].getQuantity() + quantity);
                inventory[i].setexpirationDate(expDate);
                break;
            }
        }
    }
    else {
        cout << "Ingredient (" << name << ") does not exist in inventory - Adding ingredient..." << endl;
        inventory.push_back(Ingredient(name, quantity, expDate));
    }
    
    cout << "Ingredient (" << name << ") added to inventory." << endl;
}

void Inventory::updateIngredient() { //DONE
    cout << "What is the name of the ingredient you would like to update? ";
    string name;
    cin >> name;

    for (long unsigned int i = 0; i < name.length(); i++) {
        name[i] = toupper(name[i]);
    }

    for (long unsigned int i = 0; i < inventory.size(); i++) {
            if (inventory[i].getName() == name) {
                cout << "Ingredient found." << endl;
                
                cout << "Current Ingredient Information (Name, Quantity, and Expiration Date): " << inventory[i].getName() << ", " << inventory[i].getQuantity() << ", " << put_time(&inventory[i].getexpirationDate(), "%Y-%m-%d") << endl;
                
                char choice;
                
                // Update Name
                while (true) {
                    cout << "Would you like to update Name? (Y/N): ";
                    cin >> choice;
                    choice = toupper(choice);
                    if (choice == 'Y' || choice == 'N') {
                        break;
                    } else {
                        cout << "Invalid input. Please enter 'Y' or 'N'." << endl;
                    }
                }
                if (choice == 'Y') {
                    cout << "Enter the new name: ";
                    string newName;
                    cin >> newName;
                    for (long unsigned int j = 0; j < newName.length(); j++) {
                        newName[j] = toupper(newName[j]);
                    }
                    inventory[i].setName(newName);
                    cout << "Name updated." << endl;
                }

                choice = 'Y';
                // Update Quantity
                while (true) {
                    cout << "Would you like to update Quantity? (Y/N): ";
                    cin >> choice;
                    choice = toupper(choice);
                    if (choice == 'Y' || choice == 'N') {
                        break;
                    } else {
                        cout << "Invalid input. Please enter 'Y' or 'N'." << endl;
                    }
                }
                if (choice == 'Y') {
                    double quantity;
                    while (true) {
                        cout << "Enter the new quantity: ";
                        cin >> quantity;
                        if (cin.fail() || !isValidQuantity(quantity)) {
                            cin.clear(); // clear the error state
                            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discard invalid input
                            cout << "Invalid input. Please enter a positive number greater than 0." << endl;
                        } else {
                            break;
                        }
                    }
                    inventory[i].setQuantity(quantity);
                    cout << "Quantity updated." << endl;
                }

                choice = 'Y';
                // Update Expiration Date
                while (true) {
                    cout << "Would you like to update Expiration Date? (Y/N): ";
                    cin >> choice;
                    choice = toupper(choice);
                    if (choice == 'Y' || choice == 'N') {
                        break;
                    } else {
                        cout << "Invalid input. Please enter 'Y' or 'N'." << endl;
                    }
                }
                if (choice == 'Y') {
                    string expirationInput;
                    do {
                        cout << "Enter the new expiration date (mm/dd/yyyy): ";
                        cin >> expirationInput;
                        if (!isValidDate(expirationInput)) {
                            cout << "Invalid date. Please try again." << endl;
                        }
                    } while (!isValidDate(expirationInput));
                    tm expDate = Ingredient::userTimeInput(expirationInput);
                    inventory[i].setexpirationDate(expDate);
                    cout << "Expiration date updated." << endl;
                }
                cout << "New Ingredient Information (Name, Quantity, and Expiration Date): " << inventory[i].getName() << ", " << inventory[i].getQuantity() << ", " << put_time(&inventory[i].getexpirationDate(), "%Y-%m-%d") << endl;
                return;
            }
        }
    cout << "Ingredient not found." << endl;
}

void Inventory::deleteIngredient() {
    if (inventory.size() == 0) {
        cout << "Inventory is empty, cannot delete any ingredients." << endl;
        return;
    }

    cout << "Enter the name of the ingredient to delete: ";
    string name;
    cin >> name;

    for (long unsigned int i = 0; i < name.length(); i++) {
        name[i] = toupper(name[i]);
    }

    // Loop through inventory and delete the ingredient by name
    for (auto it = inventory.begin(); it != inventory.end(); ++it) {
        if (it->getName() == name) {
            inventory.erase(it);
            cout << "Ingredient '" << name << "' deleted successfully." << endl;
            return;
        }
    }
    cout << "Ingredient '" << name << "' not found." << endl;
}

void Inventory::displayMenu() { //DONE
    cout << "Please select an option: " << endl;
    cout << "1. Add Ingredient" << endl;
    cout << "2. Update Ingredient" << endl;
    cout << "3. Delete Ingredient" << endl;
    cout << "4. Display Inventory" << endl;
    cout << "5. View Grocery List" << endl;
    cout << "6. Return to Main Menu" << endl;
    cout << endl;
}

void Inventory::displayInventory() { //DONE
    if (inventory.empty()) {
        cout << "Inventory is empty." << endl;
        return;
    }

    //screen header
    cout << "----------------------------------------------" << endl;
    cout << "--                                          --" << endl;
    cout << "--                 INVENTORY                --" << endl;
    cout << "--                                          --" << endl;
    cout << "----------------------------------------------" << endl;


    cout << "Current Inventory: " << endl;
    cout << "----------------------------------------------" << endl;
    cout << "| " << setw(12) << left << "Ingredient" << " | " << setw(8) << left << "Quantity" << " | " << setw(15) << left << "Expiration Date"  << "  | " << endl;
    cout << "|--------------|----------|------------------|" << endl;
    
    for (long unsigned int i = 0; i < inventory.size(); i++) {
        cout << "| " << setw(12) << left << inventory[i].getName() << " | " << setw(8) << left << inventory[i].getQuantity() << " | " << put_time(&inventory[i].getexpirationDate(), "%Y-%m-%d") << "       | " << endl;
    }
    cout << "----------------------------------------------" << endl;
    cout << endl;
}

void Inventory::saveToFile(const string& filename) const {
    ofstream outFile(filename);

    if (!outFile) {
        cerr << "Error opening file for saving inventory.\n";
        return;
    }

    outFile << inventory.size() << "\n";  // Save number of ingredients

    for (const Ingredient& ingredient : inventory) {
        outFile << ingredient.getName() << " "
                << ingredient.getQuantity() << " "
                << put_time(&ingredient.getexpirationDate(), "%m/%d/%Y") << "\n";
    }

    outFile.close();
    cout << "Inventory successfully saved to " << filename << endl;
}

void Inventory::loadFromFile(const string& filename) {
    ifstream inFile(filename);

    if (!inFile) {
        cerr << "Error opening file for loading inventory.\n";
        return;
    }

    int numIngredients;
    inFile >> numIngredients;
    inFile.ignore();

    inventory.clear();  // Clear current inventory before loading

    for (int i = 0; i < numIngredients; i++) {
        string line;
        if (!getline(inFile, line)) {
            cerr << "Error reading ingredient line.\n";
            continue;
        }

        istringstream iss(line);
        vector<string> words;
        string word;
        
        while (iss >> word) {
            words.push_back(word);
        }

        if (words.size() < 3) {
            cerr << "Invalid ingredient format in inventory file.\n";
            continue;
        }

        string expirationStr = words[words.size() - 1];
        double quantity;

        try {
            quantity = stod(words[words.size() - 2]);
        } catch (exception& e) {
            cerr << "Error converting quantity for ingredient.\n";
            continue;
        }

        words.pop_back();  // Remove expiration date
        words.pop_back();  // Remove quantity
        string name = "";
        for (const string& w : words) {
            if (!name.empty()) name += " ";
            name += w;
        }

        tm expirationDate = Ingredient::userTimeInput(expirationStr);

        inventory.push_back(Ingredient(name, quantity, expirationDate));
    }

    inFile.close();
    cout << "Inventory successfully loaded from " << filename << endl;
}

void Inventory::updateIngredientQuantity(const string& name, double quantityChange) {
    for (auto& ingredient : inventory) {
        if (ingredient.getName() == name) {
            ingredient.setQuantity(ingredient.getQuantity() + quantityChange);
            if (ingredient.getQuantity() < 0) {
                ingredient.setQuantity(0);
            }
            return;
        }
    }
}

void Inventory::run() { //DONE
    int choice = 0;
    cout << "===== Inventory Screen =====" << endl;
    cout << endl;
    displayInventory();
    cout << endl;
    displayMenu();
    
    while (true) {
        cout << "Enter your choice: ";
        cin >> choice;

        if (cin.fail() || choice < 1 || choice > 6) {
            cin.clear(); // clear the error state
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discard invalid input
            cout << "Invalid choice. Please enter a number between 1 and 6." << endl;
            continue;
        }

        switch (choice) {
            case 1:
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
                continue;
            case 2:
                cout << "Updating ingredient..." << endl;
                cout << endl;
                updateIngredient();
                while (true) {
                    cout << "Would you like to update another ingredient in the inventory? (Y/N): ";
                    string option = "Y";
                    cin.ignore();
                    getline(cin, option);
                    if (cin.fail() || toupper(option[0]) != 'Y') {
                        break; // Exit the function if the input is not 'Y'
                    }
                    else {
                        updateIngredient();
                    }
                }
                cout << endl;
                displayMenu();
                continue;
            case 3:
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
                continue;
            case 4:
                cout << "Displaying inventory..." << endl;
                cout << endl;
                displayInventory();
                displayMenu();
                continue;
            case 5:
                cout << "Viewing Grocery list..." << endl;
                return;
                // gl->run(); // change once grocery list is implemented, currently just returns to main menu screen
            case 6:
                cout << "Returning to Main Menu..." << endl;
                return;
        }
    }
}

Ingredient Inventory::getIngredientFromInventoryList(const string& name) const {
    string upperName = name;
    for (char& c : upperName) {
        c = toupper(c);
    }

    for (long unsigned int i = 0; i < inventory.size(); i++) {
        if (inventory[i].getName() == upperName) {
            return inventory[i];
        }
    }
    return Ingredient();
}