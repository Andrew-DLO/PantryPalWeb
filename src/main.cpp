#include <iostream>
#include "../header/mainMenu.h"
#include "../header/inventory.h"
#include "../header/recipeScreen.h"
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
   void run(Inventory* inv, RecipeScreen* recipeScreen, GroceryList* gl) {
       recipeScreen->run(*inv, *gl);
   }
}




namespace groceryList {
   void run(Inventory* inv, GroceryList* gl) {
       //std::cout << "Grocery List stub function.\n";
       gl->run();
   }
}
#endif


#ifndef TESTING  // Exclude main() during testing
int main() {
   Inventory inv;
   RecipeScreen recipeScreen(inv);
   GroceryList gl(&inv);


   inv.loadFromFile("inventoryList.txt");
   recipeScreen.loadFromFile("recipeList.txt");
   gl.loadFromFile("groceryList.txt");


   cout << "\n===== Welcome to Pantry Pal! =====" << endl;
   cout << "This program is meant to help:" << endl;
   cout << "- Manage a household kitchen inventory," << endl;
   cout << "- Assist with recipe preparation by creating, editing, and checking current inventory," << endl;
   cout << "- Simplify grocery shopping for items needed to make recipes" << endl;
   cout << "\nPlease select from the following options:\n";


   return mainMenu(&inv, &recipeScreen, &gl);
}
#endif  // TESTING