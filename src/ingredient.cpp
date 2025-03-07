#include "../header/ingredient.h"
using namespace std;

bool Ingredient::isExpired() const {
    time_t now = time(nullptr);
    time_t expTime = mktime(const_cast<tm*>(&expirationDate)); 
    return now > expTime;
}

bool Ingredient::ExpiringSoon() const {
    time_t now = time(nullptr);
    tm nextWeek = *localtime(&now);
    nextWeek.tm_mday += 7;  //move the date 7 days ahead
    mktime(&nextWeek); // Normalize the date structure

    time_t expTime = mktime(const_cast<tm*>(&expirationDate));

    return expTime <= mktime(&nextWeek) && expTime > now;
}

// mm/dd/yyyy
tm Ingredient::userTimeInput(const string& expirationInput) {
    tm timeStruct = {};  // initialize empty time structure
    istringstream ss(expirationInput); 
    char seperator;  // To store '/' separators

    // Parse the input string: mm/dd/yyyy
    ss >> timeStruct.tm_mon >> seperator >> timeStruct.tm_mday >> seperator >> timeStruct.tm_year;

    // Adjust values tm
    timeStruct.tm_year -= 1900; // Years since 1900
    timeStruct.tm_mon -= 1;     // Months are 0-based in struct tm

    return timeStruct;

}

void Ingredient::display() const {
    cout << "Ingredient: " << ingredientName << endl
        << "Quantity: " << quantity << endl
        << "Expiration Date: " << put_time(&expirationDate, "%Y-%m-%d") << endl
        << "Expired: " << (isExpired() ? "Yes" : "No") << endl;
}