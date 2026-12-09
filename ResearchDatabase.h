#ifndef RESEARCHDATABASE_H
#define RESEARCHDATABASE_H

#include <string>
#include "Opportunities.h"
using namespace std;

class ResearchDatabase {
private:
    static const int size = 100;
    Opportunities opportunities[size];
    int opportunityCount = 0;

public:
    int getOpportunityCount() const;
    Opportunities getOpportunity(int index) const;
    bool addOpportunity(Opportunities opportunity);
    bool editOpportunity(int index, Opportunities opportunity);
    bool removeOpportunity(int index);
    void clearOpportunities();
    void displayOpportunities() const;
    void displayRelevant(string educationLevel) const;
};

#endif
