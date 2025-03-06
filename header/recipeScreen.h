#ifndef RECIPESCREEN_H
#define RECIPESCREEN_H

#include <vector>
#include <string>
#include "recipe.h"

class RecipeScreen {
    private:
        vector<Recipe> recipeList;
        Inventory& inventory;
    public:
        RecipeScreen(Inventory& inv) : inventory(inv) {}
        void addRecipe();
        void editRecipe();
        void deleteRecipe();
        void displayRecipes() const;
        void run();
};

#endif