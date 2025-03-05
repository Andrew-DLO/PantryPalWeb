#ifndef RECIPE_H
#define RECIPE_H

#include <vector>
#include <string>
#include "inventory.h"

class Recipe {
    private:
        string recipeName = "";
        vector<Ingredient> recipe;
        void displayExpiringItems(const Inventory& inv) const;
    public:
        void addIngredientToRecipe(Inventory& inv);
        void updateIngredientInRecipe();
        void deleteIngredientInRecipe();
};

#endif

