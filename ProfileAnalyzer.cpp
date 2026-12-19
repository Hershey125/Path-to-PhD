#include <iostream>
#include <cctype>
#include "ProfileAnalyzer.h"
using namespace std;

ProfileAnalyzer::ProfileAnalyzer(const IdealStudent& benchmark) : ideal(benchmark) {}

static string normalize(string text) {
    string result;
    for (unsigned char c : text) {
        if (!isspace(c)) result += tolower(c);
    }
    return result;
}

void ProfileAnalyzer::analyzeProfile(const Student& student, bool print) {
    printReport = print;
    clearRecommendations();
    if (printReport) cout << "\n=== Profile Analysis ===\n";
    if (printReport) cout << "Your goal: " << student.getAcademicGoal() << "\n";
    if (printReport) cout << "Sample EE PhD focus: " << ideal.getAcademicGoal() << "\n";
    analyzeGPA(student);
    analyzeExperiences(student);
    analyzeSkills(student);
}

void ProfileAnalyzer::analyzeGPA(const Student& student) {
    if (student.getGPA() < 0) {
        if (printReport) cout << "GPA: not provided (skipped)\n";
        return;
    }
    if (printReport) cout << "GPA: " << student.getGPA() << " | Target: " << ideal.getGPA() << "\n";
    if (student.getGPA() < ideal.getGPA()) {
        addRecommendation(Recommendation("Improve your GPA",
            "Meet with an advisor to plan which classes to focus on next term.", "HIGH"));
    }
}

void ProfileAnalyzer::analyzeExperiences(const Student& student) {
    research = internships = 0;
    for (int i = 0; i < student.getExperienceCount(); i++) {
        string type = normalize(student.getExperience(i).getType());
        if (type == "research") research++;
        else if (type == "internship") internships++;
    }

    if (printReport) cout << "Research experiences: " << research << " | Target: " << ideal.getResearchCount() << "\n";
    if (printReport) cout << "Internships: " << internships << " | Target: " << ideal.getInternshipCount() << "\n";
    if (research < ideal.getResearchCount()) {
        addRecommendation(Recommendation("Gain research experience",
            "Ask a professor about joining a research project in your field.", "HIGH"));
    }
    if (internships < ideal.getInternshipCount()) {
        addRecommendation(Recommendation("Look for an internship",
            "Find a summer internship related to your major.", "MEDIUM"));
    }
}

void ProfileAnalyzer::analyzeSkills(const Student& student) {
    matches = 0;
    for (int i = 0; i < ideal.getSkillCount(); i++) {
        string target = ideal.getSkill(i);
        bool found = false;
        for (int j = 0; j < student.getSkillCount(); j++) {
            if (normalize(student.getSkill(j).getName()) == normalize(target)) {
                found = true;
                break;
            }
        }
        if (found) {
            if (printReport) cout << "Matched: " << target << "\n";
            matches++;
        }
        else {
            addRecommendation(Recommendation("Learn " + target,
                "Complete a small project using " + target + " and add it to your profile.", "MEDIUM"));
        }
    }
    if (printReport) cout << "Matching skills: " << matches << " of " << ideal.getSkillCount() << "\n";
}

bool ProfileAnalyzer::addRecommendation(Recommendation recommendation) {
    if (recommendationCount >= size) return false;
    recommendations[recommendationCount] = recommendation;
    recommendationCount++;
    return true;
}

void ProfileAnalyzer::clearRecommendations() { recommendationCount = 0; }
int ProfileAnalyzer::getRecommendationCount() const { return recommendationCount; }

Recommendation ProfileAnalyzer::getRecommendation(int index) const {
    if (index < 0 || index >= recommendationCount) return Recommendation();
    return recommendations[index];
}

void ProfileAnalyzer::displayRecommendations() const {
    cout << "\n=== Recommendations ===\n";
    if (recommendationCount == 0) {
        cout << "You meet all the targets checked.\n";
        return;
    }
    string priorities[] = {"HIGH", "MEDIUM", "LOW"};
    for (const string& priority : priorities) {
        for (int i = 0; i < recommendationCount; i++) {
            if (recommendations[i].getPriority() == priority)
                recommendations[i].displayRecommendation();
        }
    }
}
