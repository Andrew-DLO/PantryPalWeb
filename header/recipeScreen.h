#ifndef RECIPESCREEN_H
#define RECIPESCREEN_H

#include <vector>
#include <string>
#include "recipe.h"

class RecipeScreen {
    private:
        vector<Recipe> recipeList;
    public:
        RecipeScreen() = default;
        void addRecipe();
        void editRecipe();
        void deleteRecipe();
        void displayRecipes() const;
};

#endif