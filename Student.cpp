#include <iostream>
#include "Student.h"
using namespace std;

Student::Student() {
    experienceCapacity = size;
    experiences = new Experience[experienceCapacity];
}

Student::Student(string studentName, string studentMajor, string educationLevel, int capacity) {
    name = studentName;
    major = studentMajor;
    education = educationLevel;
    if (capacity > 0) {
        experienceCapacity = capacity;
        experiences = new Experience[experienceCapacity];
    }
}

Student::~Student() {
    delete[] experiences;
}

string Student::getName() const { return name; }
string Student::getMajor() const { return major; }
string Student::getEducationLevel() const { return education; }
string Student::getSchool() const { return school; }
string Student::getAcademicGoal() const { return academicGoal; }

void Student::setName(string newName) { name = newName; }
void Student::setMajor(string newMajor) { major = newMajor; }
void Student::setEducationLevel(string newEducation) { education = newEducation; }
void Student::setSchool(string newSchool) { school = newSchool; }
void Student::setAcademicGoal(string newGoal) { academicGoal = newGoal; }

int Student::getExperienceCount() const { return experienceCount; }
int Student::getExperienceCapacity() const { return experienceCapacity; }

Experience Student::getExperience(int index) const {
    if(index < 0 || index >= experienceCount) {
        cout << "That experience doesn't exist." << endl;
        return Experience();
    }
    return experiences[index];
}

bool Student::addExperience(Experience experience) {
    if (experienceCount >= experienceCapacity) {
        return false;
    }
    experiences[experienceCount] = experience;
    experienceCount++;
    return true;
}

void Student::displayProfile() const {
    cout<< "\nStudent Profile\n";
    cout<<"Name: "<<name <<endl;
    cout<< "Major: " <<major << endl;
    cout<< "Education level: "<< education << endl;
    cout<< "School: " <<school<< endl;
    cout<< "Academic goal: " <<academicGoal << endl;
    cout<< "Experiences: " <<experienceCount << endl;

    if (experienceCount == 0){
    cout<<"No experiences added yet.\n";
    }
    for (int i= 0;i<experienceCount;i++) {
    cout << "\nExperience " << i + 1 << endl;
    experiences[i].displayExperience();
    }
}

double Student::getGPA() const { return gpa; }

void Student::setGPA(double value) {
    if (value == -1 || (value >= 0 && value <= 4)) gpa = value;
}

int Student::getSkillCount() const { return skillCount; }

Skill Student::getSkill(int index) const {
    if (index < 0 || index >= skillCount) return Skill();
    return skills[index];
}

bool Student::addSkill(Skill skill) {
    if (skillCount >= size) return false;
    skills[skillCount] = skill;
    skillCount++;
    return true;
}

void Student::clearSkills() { skillCount = 0; }
void Student::clearExperiences() { experienceCount = 0; }
