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

}

void RecipeScreen::deleteRecipe() {

}

void RecipeScreen::displayRecipes() const {

}