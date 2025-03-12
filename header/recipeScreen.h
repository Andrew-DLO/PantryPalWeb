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
       void saveToFile(const string& filename) const;
       void loadFromFile(const string& filename);
       RecipeScreen(Inventory& inv) : inventory(inv) {}
       void addRecipe();
       void editRecipe();
       void deleteRecipe();
       void displayRecipes() const;
       void run(Inventory& inventory, GroceryList& groceryList);


       int getRecipeListSize() const { return recipeList.size(); };
       const Recipe& getRecipeAt(int index) const { return recipeList[index]; };
       void cook(Inventory& inventory, GroceryList& groceryList);
};


#endif