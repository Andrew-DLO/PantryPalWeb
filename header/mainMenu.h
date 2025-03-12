#ifndef MAIN_MENU_H
#define MAIN_MENU_H

#include "inventory.h"
#include "recipeScreen.h"
#include "groceryList.h"

int mainMenu(Inventory* inv, RecipeScreen* recipeScreen, GroceryList *gl) ;  // Forward declaration of mainMenu function

namespace inventory {
    void run(Inventory* inv);
}

namespace recipe {
    namespace recipe { void run(Inventory* inv, RecipeScreen* recipeScreen, GroceryList* gl); }
}

namespace grocerylist {
    void run(Inventory *inv, GroceryList *gl);
}

#endif  // MAIN_MENU_H
