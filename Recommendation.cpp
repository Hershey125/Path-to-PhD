#include <iostream>
using namespace std;
#include "Recommendation.h"


Recommendation::Recommendation() {}

Recommendation::Recommendation(string message, string priority)
    : message(message), priority(priority) {}

Recommendation::Recommendation(string title, string message, string priority)
    : title(title), message(message), priority(priority) {}

string Recommendation::getMessage() const { return message; }
string Recommendation::getPriority() const { return priority; }
void Recommendation::setMessage(string value) { message = value; }
void Recommendation::setPriority(string value) { priority = value; }

void Recommendation::displayRecommendation() const {
    cout << "[" << priority << "] " << title << "\n  " << message << "\n";
}
