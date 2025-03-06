#include "../header/recipeScreen.h"

void RecipeScreen::addRecipe() {
    cout << "Enter the name of the new recipe: ";
    string name;
    getline(cin >> ws, name);

    for (int i = 0; i < name.length(); i++) {
        name[i] = toupper(name[i]);
    }

    for (int i = 0; i < recipeList.size(); i++) {
        if (recipeList[i].getIngredientAt(0).getName() == name) {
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
        if (recipeList[i].getRecipeSize() > 0) {
            return;
        } else if (recipeList[i].getIngredientAt(0).getName() == name) {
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
        }
    }
    cout << "Recipe '" << name << "' not found." << endl;
}

void RecipeScreen::deleteRecipe() {

}

void RecipeScreen::displayRecipes() const {

}