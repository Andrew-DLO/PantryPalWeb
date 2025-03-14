#include "../header/recipeScreen.h"
#include <fstream>
#include <limits>

void RecipeScreen::addRecipe() {
    cout << "Enter the name of the new recipe: ";
    string name;
    getline(cin >> ws, name);

    for (int i = 0; i < name.length(); i++) {
        name[i] = toupper(name[i]);
    }

    for (int i = 0; i < recipeList.size(); i++) {
        if (recipeList[i].getName() == name) {
            cout << "Recipe '" << name << "' already exists." << endl;
            return;
        }
    }
    Recipe newRecipe(name);
    recipeList.push_back(newRecipe);
    cout << "Recipe '" << name << "' added successfully." << endl;
}

void RecipeScreen::editRecipe() {
    if (recipeList.empty()) {
        cout << "No recipes available to edit." << endl;
        return;
    }

    cout << "Enter the name of the recipe you want to edit: ";
    string name;
    getline(cin >> ws, name);

    for (int i = 0; i < name.length(); i++) {
        name[i] = toupper(name[i]);
    }

    for (int i = 0; i < recipeList.size(); i++) {
        if (recipeList[i].getRecipeSize() > 0 && recipeList[i].getName() == name) {
            cout << "Editing recipe: " << name << endl;
            cout << "Options:" << endl << "1. Add Ingredient" << endl << "2. Update Ingredient" << endl << "3. Delete Ingredient" << endl << "4. Cancel" << endl;
            cout << "Choose an option: ";
            int choice;
            cin >> choice;
            
            switch (choice) {
                case 1:
                    recipeList[i].addIngredientToRecipe(inventory);
                    break;
                case 2:
                    recipeList[i].updateIngredientInRecipe();
                    break;
                case 3:
                    recipeList[i].deleteIngredientInRecipe();
                    break;
                case 4:
                    cout << "Exiting edit menu." << endl;
                    return;
                default:
                    cout << "Invalid option." << endl;
            }
            return;
        } else if(recipeList[i].getName() == name) {
            cout << "Recipe '" << name << "' has no ingredients to edit." << endl
                << "Would you like to add an ingredient to this recipe? (Y/N): ";

            char choice;
            cin >> choice;
            if (toupper(choice) == 'Y') {
                recipeList[i].addIngredientToRecipe(inventory);
                return;
            }
            return;
        }
    }
    cout << "Recipe '" << name << "' not found." << endl;
}

void RecipeScreen::deleteRecipe() {
    if (recipeList.empty()) {
        cout << "No recipes available to delete." << endl;
        return;
    }

    cout << "Enter the name of the recipe you want to delete: ";
    string name;
    getline(cin >> ws, name);

    for (int i = 0; i < name.length(); i++) {
        name[i] = toupper(name[i]);
    }

    for (int i = 0; i < recipeList.size(); i++) {
        if (recipeList[i].getName() == name) {
            recipeList.erase(recipeList.begin() + i);
            cout << "Recipe '" << name << "' deleted successfully." << endl;
            return;
        }
    }
    cout << "Recipe '" << name << "' not found." << endl;
}

void RecipeScreen::displayRecipes() const {
    
    cout << "----------------------------------------------" << endl;
    cout << "--                                          --" << endl;
    cout << "--                 RECIPES                  --" << endl;
    cout << "--                                          --" << endl;
    cout << "----------------------------------------------" << endl;
    
    if (recipeList.empty()) {
        cout << "No recipes available." << endl;
        return;
    }

    for (int i = 0; i < recipeList.size(); i++) {
        cout << "Recipe: " << recipeList[i].getName() << endl;

        cout << "Ingredients:" << endl;

        if (recipeList[i].getRecipeSize() == 0) {
            cout << "    No ingredients added yet." << endl;
        } else {
            for (int j = 0; j < recipeList[i].getRecipeSize(); j++) {
                cout << "   🔹 " << recipeList[i].getIngredientAt(j).getName()
                     << " - Quantity: " << recipeList[i].getIngredientAt(j).getQuantity() << endl;
            }
        }

        cout << "--------------------------------------------" << endl;
    }
}

void RecipeScreen::saveToFile(const string& filename) const {
    // Open file in truncation mode
    ofstream outFile(filename);
    if (!outFile) {
        cerr << "Error opening file for writing: " << filename << endl;
        return;
    }

    for (const Recipe& recipe : recipeList) {
        outFile << recipe.getName() << endl;
        outFile << recipe.getRecipeSize() << endl;

        for (int i = 0; i < recipe.getRecipeSize(); i++) {
            const Ingredient& ing = recipe.getIngredientAt(i);
            outFile << ing.getName() << " " << ing.getQuantity() << endl;
        }
    }

    outFile.close();
    cout << "Recipe list successfully saved to " << filename << endl;
}

void RecipeScreen::loadFromFile(const string& filename) {
    ifstream inFile(filename);
    if (!inFile) {
        cerr << "Error opening file for reading: " << filename << endl;
        return;
    }

    recipeList.clear();
    string name;
    int numIngredients;

    while (getline(inFile, name)) {
        if (!(inFile >> numIngredients)) {
            cerr << "Error reading number of ingredients for recipe: " << name << endl;
            inFile.clear();
            inFile.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        inFile.ignore();  // Ignore newline after number of ingredients

        // **🚨 Validate numIngredients to prevent huge allocations**
        if (numIngredients < 0 || numIngredients > 100) { 
            cerr << "Invalid number of ingredients (" << numIngredients 
                 << ") for recipe: " << name << ". Skipping recipe." << endl;
            inFile.clear();
            inFile.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        Recipe newRecipe(name);
        inFile.ignore();

        for (int i = 0; i < numIngredients; i++) {
            string line;
            if (!getline(inFile, line)) {
                cerr << "Error reading ingredient data for recipe: " << name << endl;
                break;
            }

            // Split the line into words
            istringstream iss(line);
            vector<string> words;
            string word;
            while (iss >> word) {
                words.push_back(word);
            }

            if (words.size() < 2) {
                cerr << "Invalid ingredient format in recipe: " << name << endl;
                continue;
            }

            // Extract the last word as quantity
            double ingQuantity;
            try {
                ingQuantity = stod(words.back());  // Convert last word to number
            } catch (exception& e) {
                cerr << "Error converting quantity for ingredient in recipe: " << name << endl;
                continue;
            }

            // Reconstruct the ingredient name
            words.pop_back();
            string ingName = "";
            for (const string& w : words) {
                if (!ingName.empty()) ingName += " ";
                ingName += w;
            }

            newRecipe.addIngredientToRecipe(Ingredient(ingName, ingQuantity));
        }

        recipeList.push_back(newRecipe);
        cout << "✅ Successfully loaded recipe: " << name << " with " << numIngredients << " ingredients.\n";
    }

    inFile.close();
}

void RecipeScreen::cook(Inventory& inventory, GroceryList& groceryList) {
    cout << "\nEnter the name of the recipe you want to cook: ";
    string recipeName;
    getline(cin >> ws, recipeName);

    for (char& c : recipeName) {
        c = toupper(c);
    }

    cout << "DEBUG: Cooking recipe: " << recipeName << endl;

    bool recipeFound = false;
    for (auto& recipe : recipeList) {
        if (recipe.getName() == recipeName) {
            recipeFound = true;
            cout << "Checking ingredients for: " << recipeName << "...\n";

            bool canCook = true;
            vector<Ingredient> missingIngredients;

            for (int i = 0; i < recipe.getRecipeSize(); i++) {
                Ingredient needed = recipe.getIngredientAt(i);
                Ingredient invIngredient = inventory.getIngredientFromInventoryList(needed.getName());

                cout << "DEBUG: Checking ingredient: " << needed.getName()
                     << " Required: " << needed.getQuantity()
                     << " In Inventory: " << (invIngredient.getName().empty() ? 0 : invIngredient.getQuantity()) << endl;

                if (invIngredient.getName().empty()) {
                    cout << "Missing ingredient: " << needed.getName() << endl;
                    canCook = false;
                    missingIngredients.push_back(needed);
                } else if (invIngredient.isExpired()) {
                    cout << "Expired ingredient: " << needed.getName() << " (cannot use it)" << endl;
                    canCook = false;
                    missingIngredients.push_back(needed);
                } else if (invIngredient.getQuantity() < needed.getQuantity()) {
                    double neededQuantity = needed.getQuantity() - invIngredient.getQuantity();
                    cout << "Not enough " << needed.getName() << ": Need " 
                         << needed.getQuantity() << ", but only have " 
                         << invIngredient.getQuantity() << endl;
                    canCook = false;
                    missingIngredients.push_back(Ingredient(needed.getName(), neededQuantity));
                }
            }

            if (canCook) {
                for (int i = 0; i < recipe.getRecipeSize(); i++) {
                    Ingredient needed = recipe.getIngredientAt(i);
                    inventory.updateIngredientQuantity(needed.getName(), -needed.getQuantity());
                }
                cout << "\nSuccessfully cooked " << recipeName << "! Ingredients have been updated in inventory.\n";
            } else {
                cout << "\nCannot cook " << recipeName << " due to missing/expired ingredients.\n";
                for (const auto& missing : missingIngredients) {
                    cout << "DEBUG: Adding missing ingredient to grocery list: " << missing.getName() << " (Need " << missing.getQuantity() << ")\n";
                    groceryList.addIngredient(missing.getName(), missing.getQuantity());
                    cout << "Added to grocery list: " << missing.getName() << " (Need " << missing.getQuantity() << ")\n";
                }
                cout << "\nPlease purchase the missing items before cooking.\n";
            }
            return;
        }
    }

    if (!recipeFound) {
        cout << "Recipe '" << recipeName << "' not found.\n";
    }
}



void RecipeScreen::run(Inventory& inventory, GroceryList& groceryList) {
    int choice = 0;

    cout << "===== Recipe Screen =====" << endl;
    cout << endl;
    displayRecipes();
    cout << endl;

    while (true) {
        cout << "Please select an option: " << endl;
        cout << "1. Add Recipe" << endl;
        cout << "2. Edit Recipe" << endl;
        cout << "3. Delete Recipe" << endl;
        cout << "4. Display All Recipes" << endl;
        cout << "5. Cook Recipe" << endl;
        cout << "6. Return to Main Menu" << endl;
        cout << endl;
        cout << "Enter your choice: ";

        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                cout << "Adding a new recipe..." << endl;
                addRecipe();
                break;

            case 2:
                cout << "Editing a recipe..." << endl;
                editRecipe();
                break;

            case 3:
                cout << "Deleting a recipe..." << endl;
                deleteRecipe();
                break;

            case 4:
                cout << "Displaying all recipes..." << endl;
                displayRecipes();
                break;

            case 5:
                cout << "Cooking Recipe..." << endl;
                cook(inventory, groceryList);
                break;

            case 6:
                cout << "Returning to Main Menu..." << endl;
                return;

            default:
                cout << "Invalid choice. Please enter a number between 1 and 5." << endl;
                break;
        }

        cout << endl;
    }
}