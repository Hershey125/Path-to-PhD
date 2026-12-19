#ifndef PROFILEANALYZER_H
#define PROFILEANALYZER_H

#include "Student.h"
#include "Recommendation.h"
using namespace std;

#include "IdealStudent.h"

class ProfileAnalyzer {
private:
    IdealStudent ideal;
    int research = 0, internships = 0, matches = 0;
    bool printReport = true;
    void analyzeGPA(const Student& student);
    void analyzeExperiences(const Student& student);
    void analyzeSkills(const Student& student);
    static const int size = 20;
    Recommendation recommendations[size];
    int recommendationCount = 0;

public:
    explicit ProfileAnalyzer(const IdealStudent& benchmark);
    void analyzeProfile(const Student& student, bool print = true);
    int getMatchedSkillCount() const { return matches; }
    int getResearchCount() const { return research; }
    int getInternshipCount() const { return internships; }
    void checkDeadlines(const Student& student);
    int getRecommendationCount() const;
    Recommendation getRecommendation(int index) const;
    bool addRecommendation(Recommendation recommendation);
    void displayRecommendations() const;
    void clearRecommendations();
};

#endif
