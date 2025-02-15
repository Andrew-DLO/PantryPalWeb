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
  - Ingredients (categorized with amounts and expiration dates)
- **Output**:
  - Viewable inventory.
  - Available and unavailable recipe ingredients based on the current inventory.
  - A running grocery list of items that are low in stock or missing.

---

## Features

### Inventory Management
- **View Inventory**: Categorized list of ingredients with amounts.
- **Input Ingredients**:
  - Categorized into:
    - Spices
    - Vegetables
    - Fruits
    - Meat
    - Condiments
    - Other
  - Include expiration dates, with:
    - Notifications for expired ingredients.
    - Automatic deletion of expired items and addition to the grocery list.
- **Trash**: Delete ingredients from the inventory.

### Recipe Input
- **Available vs. Unavailable Ingredients**:
  - Checks each ingredient in the recipe against the inventory.
  - Outputs two lists:
    - **Available Ingredients**
    - **Unavailable Ingredients**
  - Option to add unavailable ingredients to the grocery list.

### Grocery List Management
- **View Grocery List**: Numbered list of items.
- **Low Stock Automation**:
  - Automatically adds ingredients to the grocery list if stock falls below a specified threshold.
- **Clear Grocery List**:
  - Updates dynamically:
    - Removes items from the list when inventory is replenished above the threshold.

---
### Navigation Diagram
<img src="Navigation Diagram.jpg" alt="Nav Diagram" width="500">

### UML Diagram
<img src="UML Diagram.jpg" alt="UML Diagram" width="500">

### Screen Layout


