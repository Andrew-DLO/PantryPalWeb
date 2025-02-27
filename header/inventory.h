#ifndef INVENTORY_H
#define INVENTORY_H

#include <string>
#include <ctime>
#include <vector>
#include "Ingredient.h"

using namespace std;

namespace inventory {
    extern vector<Ingredient> ingredients;
    vector<string> getExpiringSoon();
    void displayInventory();
    void addIngredient();
    void editIngredient();
    void deleteIngredient(const string& name);
    void run();
}

#endif