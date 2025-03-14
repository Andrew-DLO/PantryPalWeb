#ifndef INVENTORY_H
#define INVENTORY_H

#include <string>
#include <ctime>
#include <vector>
#include "ingredient.h"
#include "groceryList.h"
using namespace std;

class Inventory {
   private:
       vector<Ingredient> inventory;

   public:
       virtual ~Inventory() {}
       void clear();
       void saveToFile(const string& filename) const;
       void loadFromFile(const string& filename);
       vector<string> getExpiringSoon();
       void addIngredient();
       void addIngredient(const Ingredient& newIngredient) {
           inventory.push_back(newIngredient);
       }
       void addIngredient(const string& name, const double& quantity); //for grocery list
       bool checkExist(const string& name) const;
       Ingredient getIngredientFromInventoryList(const string& name) const;
       bool isValidDate(const string& date) const;
       bool isValidQuantity(const double& quantity) const;
       void displayMenu();
       void displayInventory();
       virtual void updateIngredient();
       void deleteIngredient();
       const vector<Ingredient>& getIngredients() const { return inventory; };
       void updateIngredientQuantity(const string& name, double quantityChange);
       void run();
};

#endif // INVENTORY_H