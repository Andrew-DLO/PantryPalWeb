#ifndef INGREDIENT_H
#define INGREDIENT_H
#include <iostream>
#include <ctime>
#include <iomanip>
#include <sstream>
using namespace std;

class Ingredient {
    private:
        string ingredientName = "";
        int quantity = 0;
        // string category;
        tm expirationDate;
        bool hasExpirationDate = false;
        bool _isExpired;
    public:
        Ingredient(const string& name, int qty, tm expDate)
            : ingredientName(name), quantity(qty), expirationDate(expDate) {}

        Ingredient(const string& name, int qty)
            : ingredientName(name), quantity(qty) {}

        bool isExpired() const;
        bool ExpiringSoon() const;

        void display() const;

        int getQuantity() { return quantity; }
        void setQuantity(int qty) { quantity = qty;}

        string getName() const { return ingredientName; }
        void setName(string& name) { ingredientName = name; }

        static tm userTimeInput(string& expirationInput);
};

#endif