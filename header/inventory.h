#ifndef INVENTORY_H
#define INVENTORY_H

#include <string>
#include <ctime>
#include <vector>
#include "ingredient.h"
using namespace std;

class Inventory {
    private:
        vector<Ingredient> inventory;
    public:
        vector<string> getExpiringSoon();
        void addIngredient();
        void Inventory::addIngredient(const Ingredient& newIngredient) {
            inventory.push_back(newIngredient);
        }
        bool checkExist(const string& name) const;
        Ingredient getIngredientFromInventoryList(const string& name) const;
        //bool isValidDate(const string& date) const;
        void displayMenu();
        void displayInventory();
        void updateIngredient();
        void deleteIngredient();
        const vector<Ingredient>& getIngredients() const { return inventory; }
        void run();
};

#endif // INVENTORY_H