#include <iostream>
#include "../header/mainMenu.h"

using namespace std;

#ifndef TESTING  // Exclude stub functions during testing
namespace inventory {
    void run() {
        std::cout << "Inventory screen stub function.\n";
    }
}

namespace recipe {
    void run() {
        std::cout << "Recipe screen stub function.\n";
    }
}

namespace grocerylist {
    void run() {
        std::cout << "Grocery List stub function.\n";
    }
}
#else
namespace inventory { void run(); }  // Declare but do not define
namespace recipe { void run(); }
namespace grocerylist { void run(); }
#endif // TESTING

#ifndef TESTING  // Exclude main() during testing
int main() {
    
    cout << "\n===== Welcome to Pantry Pal! =====" << endl;
    cout << "This program is meant to help:" << endl;
    cout << "- Manage a household kitchen inventory," << endl;
    cout << "- Assisting with recipe preparation by creating, editing, and checking current inventory," << endl;
    cout << "- And simplifying grocery shopping for items that are needed to make recipes" << endl;
    cout << "\nPlease select from the following options:\n";

    return mainMenu();
}
#endif  // TESTING guard
