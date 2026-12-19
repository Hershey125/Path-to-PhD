#ifndef RECOMMENDATION_H
#define RECOMMENDATION_H

#include <string>
using namespace std;

class Recommendation {
private:
    string title;
    string message;
    string priority;

public:
    Recommendation(string title, string message, string priority);
    Recommendation();
    Recommendation(string message, string priority);
    string getTitle() const { return title; }
    string getMessage() const;
    string getPriority() const;
    void setMessage(string message);
    void setPriority(string priority);
    void displayRecommendation() const;
};

#endif
