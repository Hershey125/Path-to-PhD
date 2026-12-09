#ifndef PROFILEANALYZER_H
#define PROFILEANALYZER_H

#include "Student.h"
#include "Recommendation.h"
using namespace std;

class ProfileAnalyzer {
private:
    static const int size = 20;
    Recommendation recommendations[size];
    int recommendationCount = 0;

public:
    void analyzeProfile(const Student& student);
    void checkExperiences(const Student& student);
    void checkSkills(const Student& student);
    void checkDeadlines(const Student& student);
    int getRecommendationCount() const;
    Recommendation getRecommendation(int index) const;
    bool addRecommendation(Recommendation recommendation);
    void displayRecommendations() const;
    void clearRecommendations();
};

#endif
