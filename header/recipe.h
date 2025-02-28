#ifndef RECIPE_H
#define RECIPE_H

#include <vector>
#include <string>
#include "inventory.h"

class Recipe {
    void displayExpiringItems(const Inventory& inv) const;
    void displayRecipeScreen();
};

#endif

