#include <iostream>
#include <sstream>
#include <string>
#include "Student.h"
#include "Experience.h"
using namespace std;

int main() {
    string name, major, education, school, academicGoal;
    int numberOfExperiences = 0;

    cout <<"Create your student profile\n";
    cout <<"Name: ";
    if (!getline(cin,name))return 1;
    cout <<"Major: ";
    if (!getline(cin,major))return 1;
    cout <<"Education level: ";
    if (!getline(cin,education))return 1;
    cout <<"School: ";
    if (!getline(cin,school))return 1;
    cout <<"Academic goal: ";
    if (!getline(cin,academicGoal))return 1;

    while (true) {
        cout<< "How many experiences would you like to add? (0-100): ";
        string line;
        string extra;
        if (!getline(cin, line)) return 1;
        stringstream input(line);
        if (input >> numberOfExperiences && !(input >> extra)
            && numberOfExperiences >= 0 && numberOfExperiences <= 100) {
            break;
        }
        cout << "Enter a whole number from 0 to 100.\n";
    }

    Student student(name, major, education, numberOfExperiences);
    student.setSchool(school);
    student.setAcademicGoal(academicGoal);

    for (int i = 0; i < numberOfExperiences; i++) {
        string title, organization, type, description;

        cout << "\nEnter experience " << i + 1 << endl;
        cout << "Title: ";
        if (!getline(cin, title)) return 1;
        cout << "Organization: ";
        if (!getline(cin, organization)) return 1;
        cout << "Type (research, internship, or another experience): ";
        if (!getline(cin, type)) return 1;
        cout << "Description: ";
        if (!getline(cin, description)) return 1;

        Experience experience;
        experience.setId(i + 1);
        experience.setTitle(title);
        experience.setOrganization(organization);
        experience.setType(type);
        experience.setDescription(description);

        if (!student.addExperience(experience)) {
            cout << "There is no more room for experiences in this profile.\n";
            return 1;
        }
    }

    student.displayProfile();
    return 0;
}
