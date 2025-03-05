#ifndef RECIPE_H
#define RECIPE_H

#include <vector>
#include <string>
#include "inventory.h"

class Recipe {
    private:
        string recipeName = "";
        vector<Ingredient> recipe;
    public:
        Recipe() = default;
        Recipe(const string& name) : recipeName(name)  {}
        void addIngredientToRecipe(Inventory& inv);
        void updateIngredientInRecipe();
        void deleteIngredientInRecipe();
        int getRecipeSize() const { return recipe.size(); }
        const Ingredient& getIngredientAt(int index) const { return recipe[index]; }
        void displayExpiringItems(const Inventory& inv) const;
};

#endif
