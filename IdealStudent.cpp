#include <sstream>
#include "IdealStudent.h"

IdealStudent::IdealStudent() {
    gpa = 3.5;
    researchCount = 3;
    internshipCount = 1;
}

bool IdealStudent::loadFocus(const string& line) {
    istringstream row(line);
    if (!getline(row, academicGoal, '|') || academicGoal.empty()) return false;

    skillCount = 0;
    string skill;
    while (getline(row, skill, '|')) {
        if (skill.empty() || skillCount == maxSkills) return false;
        skills[skillCount] = skill;
        skillCount++;
    }
    return skillCount > 0;
}

string IdealStudent::getAcademicGoal() const { return academicGoal; }
double IdealStudent::getGPA() const { return gpa; }
int IdealStudent::getResearchCount() const { return researchCount; }
int IdealStudent::getInternshipCount() const { return internshipCount; }
int IdealStudent::getSkillCount() const { return skillCount; }

string IdealStudent::getSkill(int index) const {
    if (index < 0 || index >= getSkillCount()) return "";
    return skills[index];
}
