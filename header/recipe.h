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
        void addIngredientToRecipe(const Ingredient& ing);
        void updateIngredientInRecipe();
        void deleteIngredientInRecipe();

        string getName() const { return recipeName; }
        void setName(string& name) { recipeName = name; }

        int getRecipeSize() const { return recipe.size(); }
        const Ingredient& getIngredientAt(int index) const { return recipe[index]; }
        void displayExpiringItems(const Inventory& inv) const;
        void loadIngredientToRecipe(const Ingredient& ing);

};

#endif
