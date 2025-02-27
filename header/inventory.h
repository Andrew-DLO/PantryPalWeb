#ifndef INVENTORY_H
#define INVENTORY_H

#include <string>
#include <ctime>
#include "Ingredient.h"

using namespace std;

namespace inventory {
    extern vector<Ingredient> ingredients;
    extern vector<string> getExpiringSoon();
    void displayInventory();
    void addIngredient();
    void editIngredient();
    void deleteIngredient(const string& name);
    void run();
}

#endif