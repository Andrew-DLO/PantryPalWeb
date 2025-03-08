#include <iostream>
#include "../header/mainMenu.h"
#include "../header/inventory.h"
#include "../header/groceryList.h"

using namespace std;

#ifndef TESTING  // Exclude stub functions during testing
namespace inventory {
    void run(Inventory* inv) {
        // std::cout << "Inventory screen stub function.\n";
        inv->run();
    }
}

namespace recipe {
    void run() {
        std::cout << "Recipe screen stub function.\n";
    }
}

namespace grocerylist {
    void run(GroceryList* gl) {
        gl->run();
    }
}
#endif  // TESTING

#ifndef TESTING  // Exclude main() during testing
int main() {
    Inventory inv;
    GroceryList gl(&inv);
    cout << "\n===== Welcome to Pantry Pal! =====" << endl;
    cout << "This program is meant to help:" << endl;
    cout << "- Manage a household kitchen inventory," << endl;
    cout << "- Assist with recipe preparation by creating, editing, and checking current inventory," << endl;
    cout << "- Simplify grocery shopping for items needed to make recipes" << endl;
    cout << "\nPlease select from the following options:\n";

    return mainMenu(&inv, &gl);
}
#endif  // TESTING
