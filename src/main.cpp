#include <iostream>
#include "../header/mainMenu.h"
#include "../header/inventory.h"

using namespace std;

namespace inventory {
    void run(Inventory* inv) {
        // std::cout << "Inventory screen stub function.\n";
        inv->run(inv);
    }
}

namespace recipe { 
    void run(Inventory* inv, RecipeScreen* recipeScreen) {
        recipeScreen->run(); 
    }
}


namespace grocerylist {
    void run(GroceryList* gl) {
        gl->run(gl);
    }
}

#ifndef TESTING  // Exclude main() during testing
int main() {
    Inventory inv;
    RecipeScreen recipeScreen(inv);

    inv.loadFromFile("inventoryList.txt");
    recipeScreen.loadFromFile("recipeList.txt");

    GroceryList gl(&inv);
    cout << "\n===== Welcome to Pantry Pal! =====" << endl;
    cout << "This program is meant to help:" << endl;
    cout << "- Manage a household kitchen inventory," << endl;
    cout << "- Assist with recipe preparation by creating, editing, and checking current inventory," << endl;
    cout << "- Simplify grocery shopping for items needed to make recipes" << endl;
    cout << "\nPlease select from the following options:\n";

    return mainMenu(&inv, &recipeScreen);
}
#endif  // TESTING
