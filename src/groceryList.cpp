#include "../header/groceryList.h"
#include <iostream>
#include <iomanip>
#include <ctime>
#include <limits>
#include <algorithm>
#include <fstream>

bool GroceryList::checkExist(const string& name) const { //DONE
   string name2 = name;
   for (long unsigned int i = 0; i < name2.length(); i++) {
       name2[i] = toupper(name2[i]);
   }
  
   for (long unsigned int i = 0; i < groceryItems.size(); i++) {
       if (groceryItems[i].getName() == name2) {
           return true;
       }
   }
   return false;
}

bool GroceryList::isValidQuantity(const double& quantity) const { //DONE
   if (quantity <= 0) {
       return false;
   }
   return true;
}

void GroceryList::addIngredient() {
   cout << "Enter the name of the ingredient you would like to add (singular): ";
   string name;
   getline(cin >> ws, name);

   for (long unsigned int i = 0; i < name.length(); i++) {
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
  
   groceryItems.push_back(Ingredient(name, quantity));
   cout << name << " has been added to the grocery list with quantity " << quantity << "." << endl;
}

void GroceryList::addIngredient(const string& name, double quantity) {
   string upperName = name;
   for (char& c : upperName) {
       c = toupper(c);
   }

   // Check if the ingredient already exists in grocery list
   for (auto& ingredient : groceryItems) {
       if (ingredient.getName() == upperName) {
           ingredient.setQuantity(ingredient.getQuantity() + quantity);
           cout << "Updated quantity of " << upperName << " in the grocery list to " << ingredient.getQuantity() << endl;
           return;
       }
   }

   // If not found, add a new ingredient entry
   groceryItems.push_back(Ingredient(upperName, quantity));
   cout << "Added " << upperName << " (Quantity: " << quantity << ") to the grocery list.\n";
}

void GroceryList::deleteIngredient() {
   if (groceryItems.size() == 0) {
       cout << "Grocery List is empty, cannot delete any ingredients." << endl;
       return;
   }

   cout << "Enter the name of the ingredient to delete: ";
   string name;
   cin >> name;


   for (long unsigned int i = 0; i < name.length(); i++) {
       name[i] = toupper(name[i]);
   }
   // Loop through inventory and delete the ingredient by name
  
   auto it = find_if(groceryItems.begin(), groceryItems.end(), [&name](const Ingredient& ingredient) {
       return ingredient.getName() == name;
   });

   if (it != groceryItems.end()) {
       groceryItems.erase(it);
       cout << "Ingredient '" << name << "' has been deleted successfully from the grocery list." << endl;
   } else {
       cout << "Ingredient '" << name << "' not found in grocery list." << endl;
   }

}

void GroceryList::deleteIngredient(const string& name) {
   string name2 = name;
   for (long unsigned int i = 0; i  < name2.length(); i++) {
       name2[i] = toupper(name2[i]);
   }
   for (long unsigned int i = 0; i < groceryItems.size(); i++) {
       if (groceryItems[i].getName() == name2) {
           groceryItems.erase(groceryItems.begin() + i);
           cout << name2 << " has been deleted from the grocery list." << endl;
           return;
       }
   }
}

void GroceryList::editIngredient() {
   if (groceryItems.size() == 0) {
       cout << "Grocery List is empty, cannot edit any ingredients." << endl;
       return;
   }
   cout << "Enter the name of the ingredient you would like to edit: ";
   string name;
   cin >> name;
   for (long unsigned int i = 0; i < name.length(); i++) {
       name[i] = toupper(name[i]);
   }
   for (long unsigned int i = 0; i < groceryItems.size(); i++) {
       if (groceryItems[i].getName() == name) {
           cout << "Ingredient found." << endl;
           cout << "Current Ingredient Information (Name, Quantity): " << groceryItems[i].getName() << ", " << groceryItems[i].getQuantity() << endl;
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
               groceryItems[i].setName(newName);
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
               groceryItems[i].setQuantity(quantity);
               cout << "Quantity updated." << endl;
           }
           return;
       }
   }
   cout << "Ingredient not found." << endl;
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

void GroceryList::displayMenu() { //DONE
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
   if (groceryItems.size() == 0) {
       cout << "Grocery List is empty, cannot purchase any ingredients." << endl;
       return;
   }

   cout << "Enter the name of the ingredient to purchase: ";
   string name;
   cin >> name;

   if (!checkExist(name)) {
       cout << "Ingredient not found in grocery list, cannot be added to inventory." << endl;
       return;
   }

   for (long unsigned int i = 0; i < name.length(); i++) {
       name[i] = toupper(name[i]);
   }
  
   for (long unsigned int i = 0; i < groceryItems.size(); i++) {
       if (groceryItems[i].getName() == name) {
           cout << "Purchasing " << name << "..." << endl;
           inventory->addIngredient(name, groceryItems[i].getQuantity());
           deleteIngredient(name);
           cout << name << " has been purchased and added to the inventory." << endl;
           return;
       }
   }
}


void GroceryList::purchaseAll() {
   if (groceryItems.size() == 0) {
       cout << "Grocery List is empty, cannot purchase any ingredients." << endl;
       return;
   }
   cout << "Purchasing all ingredients..." << endl;

   for (long unsigned int i = 0; i < groceryItems.size(); i++) {
       inventory->addIngredient(groceryItems[i].getName(), groceryItems[i].getQuantity());
   } 

   groceryItems.clear(); // clears the grocery list
   cout << "All ingredients have been purchased and added to the inventory." << endl;
}


void GroceryList::saveToFile(const string& filename) const {
   ofstream outFile(filename, ios::trunc); // Open in truncate mode to clear previous data
   if (!outFile) {
       cerr << "Error opening file for writing: " << filename << endl;
       return;
   }

   for (const Ingredient& item : groceryItems) {
       outFile << item.getName() << " " << item.getQuantity() << endl;
   }

   outFile.close();
   cout << "Grocery list successfully saved to " << filename << endl;
}


void GroceryList::loadFromFile(const string& filename) {
   ifstream inFile(filename);
   if (!inFile) {
       cerr << "Warning: No previous grocery list found. Starting with an empty list." << endl;
       return;
   }

   groceryItems.clear();
    string line;

    while (getline(inFile, line)) {
        if (line.empty()) continue;

        istringstream iss(line);
        vector<string> words;
        string word;

        while (iss >> word) {
            words.push_back(word);
        }

        if (words.size() < 2) {
            cerr << "Invalid grocery list format: " << line << endl;
            continue;
        }

        double quantity;
        try {
            quantity = stod(words.back());
        } catch (exception& e) {
            cerr << "Error converting quantity for item: " << line << endl;
            continue;
        }

        // Reconstruct multi-word ingredient name (excluding last word)
        words.pop_back();
        string name = "";
        for (const string& w : words) {
            if (!name.empty()) name += " ";
            name += w;
        }

        groceryItems.push_back(Ingredient(name, quantity));
    }

   inFile.close();
   cout << "Grocery list successfully loaded from " << filename << endl;
}
void GroceryList::run() { //DONE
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
           continue;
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
           continue;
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
           continue;
       } else if (choice == 4) {
           cout << "Displaying Grocery List..." << endl;
           cout << endl;
           displayGroceryList();
           displayMenu();
           continue;
       } else if (choice == 5) {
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
           continue;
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