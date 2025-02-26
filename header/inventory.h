#ifndef INVENTORY_H
#define INVENTORY_H

#include "Ingredient.h"
#include <vector>

class Inventory {
    private:
        vector<Ingredient> ingredients;
    public:
        void deleteIngredient(const string& name);
};

#endif
