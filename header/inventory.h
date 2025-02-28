#ifndef INVENTORY_H
#define INVENTORY_H

#include <string>
#include <ctime>
#include <vector>
#include "ingredient.h"

class Inventory {
    private:
        vector<Ingredient> inventory;
    public:
        vector<string> getExpiringSoon();
        void addIngredient();
        bool checkExist(const string& name) const;
        //bool isValidDate(const string& date) const;
        void displayMenu();
        void displayInventory();
        void updateIngredient();
        void deleteIngredient();
        void run();
};


#endif // INVENTORY_H
