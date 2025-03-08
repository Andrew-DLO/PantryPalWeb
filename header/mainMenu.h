#ifndef MAIN_MENU_H
#define MAIN_MENU_H

#include "inventory.h"
#include "recipeScreen.h"

int mainMenu(Inventory* inv, RecipeScreen* recipeScreen) ;  // Forward declaration of mainMenu function

namespace inventory {
    void run();
}

namespace recipe {
    void run();
}

namespace grocerylist {
    void run();
}

#endif  // MAIN_MENU_H
