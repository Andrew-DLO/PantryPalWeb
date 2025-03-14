#include <iostream>
#include "../header/mainMenu.h"
#include "../header/inventory.h"
#include "../header/recipeScreen.h"  // Include recipe screen
#include "../header/groceryList.h"


using namespace std;


namespace inventory { void run(Inventory* inventory);} 
namespace recipe { void run(Inventory* inventory); }
namespace grocerylist { void run(Inventory* inventory); }


int mainMenu(Inventory* inventory, RecipeScreen* recipeScreen, GroceryList* groceryList) {  // ✅ Accept RecipeScreen*

   int choice = 0;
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

       if (choice == 1) inventory->run();
       else if (choice == 2) recipeScreen->run(*inventory, *groceryList);
       else if (choice == 3) groceryList->run();
       else if (choice == 4) {
           cout << "📌 Saving data before exit...\n";
           inventory->saveToFile("inventoryList.txt");
           recipeScreen->saveToFile("recipeList.txt");
           groceryList->saveToFile("groceryList.txt");
           cout << "Exiting Pantry Pal. Goodbye!" << endl;
       }
       else cout << "Invalid choice. Please enter a number between 1 and 4." << endl;
   }

   return 0;
}