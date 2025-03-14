#include "../header/recipe.h"
#include "../header/ingredient.h"
#include "../header/inventory.h"
#include <iostream>

using namespace std;

void Recipe::displayExpiringItems(const Inventory& inv) const {
    vector<string> expiringItems;

    //Use getIngredients() instead of accessing `inventory` directly
    for (const Ingredient& item : inv.getIngredients()) {  
        if (item.ExpiringSoon()) {
            expiringItems.push_back(item.getName());
        }
    }

    if (expiringItems.empty()) {
        cout << "No ingredients are expiring within the next week.\n";
        return;
    }

    cout << "\n⚠️  WARNING: The following ingredients will expire within the next week! ⚠️\n";
    cout << "---------------------------------------------------\n";

    for (const string& item : expiringItems) {
        cout << "🔹 " << item << endl;
    }

    cout << "---------------------------------------------------\n";
    cout << "Consider using or replacing these ingredients soon!\n\n";
}

void Recipe::addIngredientToRecipe(const Ingredient& ing) {
    recipe.push_back(ing);
}

void Recipe::addIngredientToRecipe(Inventory& inv) {
    cout << "Enter the name of the ingredient you would like to add (singular): ";
    string name;
    getline(cin >> ws, name);

    for (size_t i = 0; i < name.length(); i++) {
        name[i] = toupper(name[i]);
    }
    
    if (inv.checkExist(name)) {
        cout << "Ingredient (" << name << ") exists in inventory - Adding to recipe..." << endl;
        recipe.push_back(inv.getIngredientFromInventoryList(name));
        cout << "Required quantity of (" << name << ") for this recipe? (numerical): ";
        int requiredQuantity;
        while (!(cin >> requiredQuantity) || requiredQuantity <= 0) {
            cout << "Invalid input. Enter a positive numerical value: ";
            cin.clear();
            cin.ignore(10000, '\n');
        }
        recipe.back().setQuantity(requiredQuantity);
        cout << "Ingredient (" << name << ") ("<< requiredQuantity << ") added to recipe." << endl;
        return;
    }
    
    while(true) {
        cout << "Ingredient (" << name  << ") does not exist in inventory" << endl <<
            "Would you like to add a new ingredient to inventory? (Y/N): ";
    
        char choice;
        cin >> choice;
        cout << endl;
        if (toupper(choice) == 'N') {
            return;
        } else if (toupper(choice) == 'Y') {
            inv.addIngredient();
            break;
        }
    }

    recipe.push_back(inv.getIngredientFromInventoryList(name));

    cout << "Required quantity of (" << name << ") for this recipe? (numerical): ";
    int requiredQuantity;
    while (!(cin >> requiredQuantity) || requiredQuantity <= 0) {
        cout << "Invalid input. Enter a positive numerical value: ";
        cin.clear();
        cin.ignore(10000, '\n');
    };
    recipe.back().setQuantity(requiredQuantity);
    cout << "Ingredient (" << name << ") ("<< requiredQuantity << ") added to recipe." << endl;

    cout << "Would you like to add another ingredient to this recipe? (Y/N): ";
    char choice;
    cin >> choice;
    
    if (toupper(choice) == 'Y') {
        addIngredientToRecipe(inv);
    }
}

void Recipe::loadIngredientToRecipe(const Ingredient& ing) {
    recipe.push_back(ing);
}

void Recipe::updateIngredientInRecipe() {
    if (recipe.size() == 0) {
        cout << "Recipe is empty, cannot update any ingredients." << endl;
        return;
    }

    cout << "What is the name of the ingredient you would like to update? ";
    string name;
    getline(cin >> ws, name);

    for (size_t i = 0; i < name.length(); i++) {
        name[i] = toupper(name[i]);
    }

    bool found = false;
    for (size_t i = 0; i < recipe.size(); i++) {
        if (recipe[i].getName() == name) {
            cout << "Ingredient found." << endl;
            found = true;

            cout << "Current Ingredient Information:" << endl
                 << "Name: " << recipe[i].getName() << endl
                 << "Quantity Required: " << recipe[i].getQuantity() << endl;

            cout << "Would you like to update Name? (Y/N): ";
            char choice;
            cin >> choice;
            if (toupper(choice) == 'Y') {
                cout << "Enter the new name: ";
                string newName;
                getline(cin >> ws, newName);
                recipe[i].setName(newName);
                cout << "Name updated." << endl;
            }

            cout << "Would you like to update Quantity Required? (Y/N): ";
            cin >> choice;
            if (toupper(choice) == 'Y') {
                cout << "Enter the new quantity required: ";
                double quantityRequired;
                while (!(cin >> quantityRequired) || quantityRequired <= 0) {
                    cout << "Invalid input. Enter a positive numerical value: ";
                    cin.clear();
                    cin.ignore(10000, '\n');
                }
                recipe[i].setQuantity(quantityRequired);
                cout << "Quantity Required updated." << endl;
            }
            return;
        }
    }
    if (!found) {
        cout << "Ingredient '" << name << "' not found in the recipe." << endl;
        cout << "Would you like to try again? (Y/N): ";
        char choice;
        cin >> choice;
        if (toupper(choice) == 'Y') {
            updateIngredientInRecipe();
        }
    }
}

void Recipe::deleteIngredientInRecipe() {
    if (recipe.size() == 0) {
        cout << "Recipe is empty, cannot delete any ingredients." << endl;
        return;
    }

    cout << "Enter the name of the ingredient to delete: ";
    string name;
    getline(cin >> ws, name);

    for (size_t i = 0; i < name.length(); i++) {
        name[i] = toupper(name[i]);
    }

    bool found = false;

    // Loop through recipe and delete the ingredient by name
    for (size_t i = 0; i < recipe.size(); i++) {
        if (recipe[i].getName() == name) {
            recipe.erase(recipe.begin() + i);
            found = true;
            cout << "Ingredient '" << name << "' deleted successfully." << endl;
            cout << "Would you like to delete another ingredient? (Y/N): ";
            char choice;
            cin >> choice;
            if (toupper(choice) == 'Y') {
                deleteIngredientInRecipe();
            }
            else {
                return;
            }
        }
    }
    if (!found) {
        cout << "Ingredient '" << name << "' not found." << endl;
        cout << "Would you like to try again? (Y/N): ";
        char choice;
        cin >> choice;
        if (toupper(choice) == 'Y') {
            deleteIngredientInRecipe();
        }
        else {
            return;
        }
    }
}