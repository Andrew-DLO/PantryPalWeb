# Project Title: Pantry Pal

## Group Members
- [Andrew De La Ossa](https://github.com/Andrew-DLO)
- [Fady Gouda](https://github.com/fadygouda)
- [Rithi Krishnaraj](https://github.com/rithi-krishnaraj)
- [Khushi Kunjoor](https://github.com/kkunj001)

---

## Project Description
**Pantry Pal** is a program designed to:
- Manage a household kitchen inventory.
- Assist with recipe preparation.
- Simplify grocery planning.

### Why is it important or interesting to us?
We have multiple roommates and sometimes it is difficult to keep track of what belongs to who. It is also hard to find recipes in college with the simple ingredients that we are equipped with. 


---

## Languages/Tools/Technologies
- **Languages**: C++
- **Version Control**: git, GitHub

---

## Input/Output of the Project
- **Input**:
  - Recipes
  - Ingredients (with amounts and expiration dates)
- **Output**:
  - Viewable inventory.
  - Available and unavailable recipe ingredients based on the current inventory.
  - A running grocery list of items that are low in stock or missing.

---

## Features

### Inventory Management
- **View Inventory**: List of ingredients with amounts and expiration dates.
- **Input Ingredients**:
  - Include expiration dates, with:
    - Notifications for expired ingredients.
- **Trash**: Delete ingredients from the inventory.
- **Load/Save**: When program exits, Inventory List is saved, and when the program is reloaded, Inventory List is populated with previously saved data

### Recipe Input
- **Available vs. Unavailable Ingredients**:
  - Checks each ingredient in the recipe against the inventory.
  - Outputs two lists:
    - **Unavailable Ingredients**
  - Option to add unavailable ingredients to the grocery list.
  - Cook Recipes if ingredients with required quantities and expiration dates are valid
- **Load/Save**: When program exits, Recipe List is saved, and when the program is reloaded, Recipe List is populated with previously saved data

### Grocery List Management
- **View Grocery List**: Numbered list of items.
- **Inventory Replenishment**:
  - Automatically adds ingredients to the inventory once user has purchased individual ingredient or purchase all ingredients. Then user will be prompted to update the ingredient with the correct expiration date.
- **Clear Grocery List**:
  - Updates dynamically
- **Load/Save**: When program exits, Grocery List is saved, and when the program is reloaded, Grocery List is populated with previously saved data
---
### Navigation Diagram
<img src="diagrams/Navigation Diagram.jpg" alt="Nav Diagram" width="500">

The navigation diagram for the software application designed to manage recipes, grocery lists, and inventory outlines the user flow across four main screens: the Home Screen, Recipe Screen, Inventory Screen, and Grocery List Screen. Each screen is represented by a blue box, with arrows indicating the possible navigation paths and actions that users can perform.

The Home Screen serves as the main entry point, allowing users to view recipes or check the grocery list when inventory is low. Users can add, edit, and view recipes from the Recipe Screen. Additionally, this screen allows users to add missing ingredients to their grocery list. The Inventory Screen provides a detailed view of current inventory, enabling users to see low and high stock items, add newly bought groceries, and manage items, including adding, editing, and viewing all inventory items. Users can also navigate from this screen to the grocery list. Lastly, the Grocery List Screen focuses on managing the grocery list itself, where users can edit items, check off completed items, and add newly bought groceries to the inventory.

In summary, the Home Screen acts as the starting point for users to navigate to either the Recipe or Grocery List screens, depending on their needs. The Recipe Screen allows users to manage recipes and add missing ingredients to the grocery list. The Inventory Screen provides a comprehensive view of inventory management, while the Grocery List Screen focuses on grocery list management and adding groceries to the inventory.

### UML Diagram
<img src="diagrams/UML Diagram.jpg" alt="UML Diagram" width="500">

In the system, MainMenu is a navigation hub, allowing the user to move between the screens: InventoryScreen, RecipeScreen, and GroceryListScreen. The MainMenu does not modify any data but only facilitates navigation to these screens. The relationship between MainMenu and each of these screens is an Association (Navigation), represented by solid lines from MainMenu to InventoryScreen, RecipeScreen, and GroceryListScreen, indicating that the MainMenu helps users navigate to these screens without interacting with their data.

The InventoryScreen directly interacts with the Inventory to manage and display the list of ingredients. This includes adding, removing, and updating ingredient name, quantity, and expiration date. The relationship between InventoryScreen and Ingredient class is an Association (Direct Modification and Display of Inventory), represented by a solid line from InventoryScreen to Ingredient. This relationship allows the InventoryScreen to manipulate and display the inventory data.

Similarly, GroceryListScreen directly interacts with the GroceryList to manage grocery items, such as adding missing ingredients or checking off items that have been purchased. The relationship between GroceryListScreen and GroceryList is an Association (Direct Modification and Display of Grocery List), represented by a solid line from GroceryListScreen to Ingredient Class. This relationship enables GroceryListScreen to handle the ingredients directly.

In terms of the Inventory and Ingredient relationship, Inventory contains a collection of Ingredient objects. This is represented as a light diamond on the Inventory side, which shows a composition relationship. This indicates that Inventory comprises Ingredient objects, and the inventory controls the lifecycle of the ingredients. A solid line from Inventory to Ingredient with a light diamond near the Inventory shows that one Inventory contains multiple Ingredient objects. It is important to note that inventory is initialized as an empty list and can live without ingredients initially.

Similarly, GroceryList is also related to Ingredient in a composition relationship, represented by a light diamond on the GroceryList side. When an ingredient’s quantity in the Inventory is low, it is automatically added to the GroceryList, and this relationship indicates that the GroceryList is composed of Ingredient objects that need replenishment. This is also represented by a solid line with a light diamond near the Ingredient side, indicating that GroceryList holds Ingredient objects. The GroceryList is initialized as an empty list that does not contain any ingredients.

A dark diamond on the Ingredient side represents the aggregation relationship between Ingredient and Recipe. This indicates that Ingredient objects are part of a Recipe, and the lifecycle of the Recipe depends on having ingredients. Recipe cannot exist without ingredients, so the Recipe class depends on the Ingredient class to define its contents. A solid line from Ingredient to Recipe, with a dark diamond on the Recipe side, shows that each Recipe comprises several Ingredient objects. The Recipe can be created, but it must have ingredients to function. The Recipe class must also have access to the InventoryScreen to access the inventory list in order to source ingredients for said recipe. RecipeList in the RecipeScreen is initialized as an empty list, meaning it can exist without recipes, and recipes can be added later.

Finally, the relationship between RecipeScreen and Recipe is a light diamond on the RecipeScreen side. This shows that RecipeScreen is responsible for managing and displaying Recipe objects. This is a composition relationship where RecipeScreen controls the lifecycle of the Recipe objects, as the recipes are directly handled within the screen. A solid line from RecipeScreen to Recipe, with a light diamond near the RecipeScreen, indicates that the RecipeScreen holds and manages Recipe objects in the RecipeList. Similar to Inventory and GroceryList, the RecipeScreen can exist without any recipes, but once recipes are added, the screen will manage them.

### SOLID Principles UML Diagram
<img src="diagrams/SOLID UML Diagram.jpg" alt="SOLID Diagram" width="500">

Initially, when we created the main.cpp, we had everything explicitly written out in there. We had a main menu navigator in each of our classes. To combat this using the dependency inversion principle, we created a main menu function that operates in each of our screens. We also separated the welcome message from the mainMenu so that it is only called once when the program starts. This way, the mainMenu function is not dependent on low level modules.

We applied the Single Responsibility Principle(SRP) by separating the ingredient attributes from the ingredient operations. Originally, the Ingredient Class handled both storing properties like the name, quantity, and expiration date of each ingredient and also performing actions like getters and setters for each attribute. To improve this, we have a data-focused class and a behavior-focused class so we can allow our code to be more flexible for any additional features we want to add, like ingredient category, without modifying the existing code. 

We applied the Open-Closed Principle (O) in  our inventory list screen. This new function is a getter/search function that returns an ingredient from the inventory. Other classes can use this function without changing other implementations. This change makes the code more reusable and maintainable because other functions  won't need to change any ingredient or inventory implementations to find an ingredient.

---

## Screen Layout
### Screen 1: Home Screen
- Greeting: “Welcome to Pantry Pal”
- Under greeting, a question for user input: “Which Screen would you like to access: 1 - Inventory, 2 - Recipes, 3 - Grocery List, 4 - Exit”
- Once  user has entered the number of the screen they'd like to access, they will switch to that specific screen
  
<img src="diagrams/WelcomeScreen.png" alt="WelcomeScreen" width="500">

### Screen 2: Recipe Screen
- Screen to be able to add, edit, or delete a recipe
- The recipe will be composed of ingredients/items in the inventory
- If an ingredient not available in our inventory list,the  ingredient will be added to the grocery list to be purchased
- If all the ingredients are available, we can cook the recipe, which will subtract the quantity of the ingredient that is available in the inventory list
- Notification at the top of the screen to indicate the item is expiring soon
- Option to go back to main menu

<img src="diagrams/recipe screen.png" alt="RecipeScreen" width="500">

### User Inputs for  Recipe Screen:
<img src="diagrams/recipeuserinputs1.png" alt="GroceryList" width="500">
<img src="diagrams/recipeuserinputs2.png" alt="GroceryList" width="500">

### Screen 3: Inventory Screen
- A list of ingredients currently in the inventory
- Each ingredient shows name, quantity and expiration date
- Allows viewing of list of ingredients
- Options to add, edit, and delete inventory ingredients
- Option to view grocery list
- Option to go back to main menu

### Loaded Empty Inventory:
<img src="diagrams/InventoryScreen.png" alt="InventoryScreen" width="500">

### Adding Ingredient to Inventory List: 
<img src="diagrams/AddIngredient.png" alt="AddIngredient" width="500">

### Inventory with Ingredients:
<img src="diagrams/InventoryScreenWithInventory.png" alt="InventoryScreenWithInventory" width="500">

### Update Ingredient Screen:
<img src="diagrams/UpdateInventory.png" alt="UpdateInventory" width="500">

### Screen 4: Grocery List Screen
- Options to add/delete ingredients from grocery list
- Option to edit ingredients from grocery list
- Option to purchase selected ingredients and all ingredients options; will automatically remove ingredient/ingredients from grocery list
- Automatically add quantity to specified ingredient in the Inventory List. If ingredient does not exist in the Inventory list, the ingredient will be added to the Inventory List
- Option to go back to menu/different screen

<img src="diagrams/grocery%20list%20screen.png" alt="GroceryList" width="500">

### User Inputs for Grocerylist:
<img src="diagrams/grocerylist%20UserInputs.png" alt="GroceryList" width="500">

### User Inputs for Cook Function:
<img src="diagrams/cookfunction1.png" alt="GroceryList" width="500">
<img src="diagrams/cookfunction2updated.png" alt="GroceryList" width="500">
<img src="diagrams/cookfunction3.png" alt="GroceryList" width="500">

---

### Installation Instructions
1) Clone Repository into VSCode
2) git submodule update --init --recursive; clone in base of repository
3) cmake .
4) make
5) ./bin/runMainFunctionTests

### For Testing
We created tests for each individual C++ file. We have ./bin/runGroceryTests, ./bin/runInventoryTests, ./bin/runNavigationTests, ./bin/runRecipeClassTests, ./bin/runRecipeScreenTests, and the test that runs all tests at once is ./bin/runTests. We also did valgrind on the entire program, and there were no memory leaks whatsoever

### Valgrind test link:
https://github.com/cs100/final-project-cs100projectgroup2/blob/master/diagrams/valgrind%20test.txt

