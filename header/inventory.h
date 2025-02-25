#ifndef INVENTORY_H
#define INVENTORY_H

#include <string>
#include <ctime>
#include "ingredient.h"

namespace inventory {
    void displayInventory();
    void addIngredient();
    void editIngredient();
    void deleteIngredient();
    void run();
}


#endif // INVENTORY_H