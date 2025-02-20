#include <iostream>
#include "../header/mainMenu.h"

using namespace std;

// Declare namespaces to avoid compilation errors
#ifdef TESTING
namespace inventory { void run(); }  // Declare without defining
namespace recipe { void run(); }
namespace grocerylist { void run(); }
#else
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
#endif // TESTING

int mainMenu() {
    int choice = 0;

    cout << "\n===== Welcome to Pantry Pal! =====" << endl;
    cout << "This program is meant to help:" << endl;
    cout << "- Manage a household kitchen inventory," << endl;
    cout << "- Assisting with recipe preparation by creating, editing, and checking current inventory," << endl;
    cout << "- And simplifying grocery shopping for items that are needed to make recipes" << endl;
    cout << "\nPlease select from the following options:\n";

    while (choice != 4) {
        cout << "\n===== Pantry Pal Main Menu =====" << endl;
        cout << "1. Inventory" << endl;
        cout << "2. Recipes" << endl;
        cout << "3. Grocery List" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a number between 1 and 4." << endl;
            continue;
        }

        if (choice == 1) inventory::run();
        else if (choice == 2) recipe::run();
        else if (choice == 3) grocerylist::run();
        else if (choice == 4) cout << "Exiting Pantry Pal. Goodbye!" << endl;
        else cout << "Invalid choice. Please enter a number between 1 and 4." << endl;
    }

    return 0;
}
