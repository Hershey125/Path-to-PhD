#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include "Experience.h"
#include "Skill.h"
#include "Opportunities.h"
using namespace std;

class Student {
private:
    double gpa = -1;
    string name;
    string major;
    string education;
    string school;
    string academicGoal;
    static const int size = 10;
    Experience* experiences = nullptr;
    int experienceCapacity = 0;
    Skill skills[size];
    Opportunities opportunity[size];
    int experienceCount = 0;
    int skillCount = 0;
    int opportunityCount = 0;

public:
    double getGPA() const;
    void setGPA(double value);
    Student();
    Student(string name, string major, string educationlevel, int experienceCapacity = 10);
    ~Student();
    Student(const Student& other) = delete;
    Student& operator=(const Student& other) = delete;
    string getName() const;
    string getMajor() const;
    string getEducationLevel() const;
    string getSchool() const;
    string getAcademicGoal() const;
    void setName(string name);
    void setMajor(string major);
    void setEducationLevel(string education);
    void setSchool(string school);
    void setAcademicGoal(string academicGoal);
    int getExperienceCount() const;
    int getExperienceCapacity() const;
    Experience getExperience(int index) const;
    bool addExperience(Experience experience);
    bool editExperience(int index, Experience experience);
    bool removeExperience(int index);
    void clearExperiences();
    int getSkillCount() const;
    Skill getSkill(int index) const;
    bool addSkill(Skill skill);
    bool editSkill(int index, Skill skill);
    bool removeSkill(int index);
    void clearSkills();
    int getOpportunityCount() const;
    Opportunities getOpportunity(int index) const;
    bool addOpportunity(Opportunities opportunity);
    bool editOpportunity(int index, Opportunities opportunity);
    bool removeOpportunity(int index);
    void clearOpportunities();
    void displayProfile() const;
};

#endif
