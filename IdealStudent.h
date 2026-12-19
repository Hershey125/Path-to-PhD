#ifndef IDEAL_STUDENT_H
#define IDEAL_STUDENT_H
#include <string>
using namespace std;

class IdealStudent {
private:
    string academicGoal;
    double gpa;
    int researchCount;
    int internshipCount;
    static const int maxSkills = 10;
    string skills[maxSkills];
    int skillCount = 0;

public:
    IdealStudent();
    bool loadFocus(const string& line);
    string getAcademicGoal() const;
    double getGPA() const;
    int getResearchCount() const;
    int getInternshipCount() const;
    int getSkillCount() const;
    string getSkill(int index) const;
};
#endif
