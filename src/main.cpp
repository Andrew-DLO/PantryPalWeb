#include <iostream>
#include "../header/mainMenu.h"
#include "../header/inventory.h"
#include "../header/recipeScreen.h"
#include "../header/groceryList.h"

using namespace std;

#ifndef TESTING  // Exclude stub functions during testing
namespace inventory {
   void run(Inventory* inventory) {
       // std::cout << "Inventory screen stub function.\n";
       inventory->run();
   }
}

namespace recipe {
   void run(Inventory* inventory, RecipeScreen* recipeScreen, GroceryList* groceryList) {
       recipeScreen->run(*inventory, *groceryList);
   }
}

namespace groceryList {
   void run(Inventory* inventory, GroceryList* groceryList) {
       //std::cout << "Grocery List stub function.\n";
       groceryList->run();
   }
}
#endif

#ifndef TESTING  // Exclude main() during testing
int main() {
   Inventory inventory;
   RecipeScreen recipeScreen(inventory);
   GroceryList groceryList(&inventory);

   inventory.loadFromFile("inventoryList.txt");
   recipeScreen.loadFromFile("recipeList.txt");
   groceryList.loadFromFile("groceryList.txt");

   cout << "\n===== Welcome to Pantry Pal! =====" << endl;
   cout << "This program is meant to help:" << endl;
   cout << "- Manage a household kitchen inventory," << endl;
   cout << "- Assist with recipe preparation by creating, editing, and checking current inventory," << endl;
   cout << "- Simplify grocery shopping for items needed to make recipes" << endl;
   cout << "\nPlease select from the following options:\n";
   return mainMenu(&inventory, &recipeScreen, &groceryList);
}
#endif  // TESTING