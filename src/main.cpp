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
    return mainMenu();
}
#endif  // TESTING guard
