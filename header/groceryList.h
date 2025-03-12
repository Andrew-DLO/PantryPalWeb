#ifndef GROCERYLIST_H
#define GROCERYLIST_H


#include <vector>
#include "../header/ingredient.h"
#include "../header/inventory.h"


using namespace std;


class Inventory; //forward declaration since we have circular dependency


class GroceryList {
private:
   vector<Ingredient> groceryItems;
   Inventory* inventory;


public:
   GroceryList(Inventory* inv) : inventory(inv) {}
   const vector<Ingredient>& getGroceryItems() const { return groceryItems; } //for testing
   void addIngredient();
   void addIngredient(const string& name, double quantity);
   void deleteIngredient();
   void deleteIngredient(const string& name);
   void editIngredient();
   bool checkExist(const string& name) const;
   bool isValidQuantity(const double& quantity) const;
   void purchaseIngredient();
   void purchaseAll();
   void displayGroceryList() const;
   void displayMenu();
   void loadFromFile(const string& filename);
   void saveToFile(const string& filename) const;
   void run();
};


#endif // GROCERYLIST_H