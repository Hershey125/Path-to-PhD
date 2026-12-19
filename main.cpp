#include <fstream>
#include <vector>
#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include "Student.h"
#include "Experience.h"
#include "Dashboard.h"
#include <unistd.h>
using namespace std;

bool askYesNo(const string& question, bool& yes) {
    string answer;
    while (true) {
        cout << question << " (y/n): ";
        if (!getline(cin, answer)) return false;
        istringstream input(answer);
        string word, extra;
        if (input >> word && !(input >> extra)) {
            for (char& c : word) c = tolower(static_cast<unsigned char>(c));
            if (word == "y" || word == "yes" || word == "n" || word == "no") {
                yes = word == "y" || word == "yes";
                return true;
            }
        }
        cout << "Please enter yes or no.\n";
    }
}

bool loadOptions(vector<IdealStudent>& options) {
    ifstream file("data/ee_skills.txt");
    if (!file) {
        cout << "Cannot open data/ee_skills.txt. Run from the project folder.\n";
        return false;
    }

    string line;
    while (getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        IdealStudent option;
        if (!option.loadFocus(line)) {
            cout << "Each EE focus needs a name and 1 to 10 skills.\n";
            return false;
        }
        options.push_back(option);
    }
    if (options.empty()) {
        cout << "No EE focus areas found in data/ee_skills.txt.\n";
        return false;
    }

    return true;
}

int textMode() {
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

    string answer;
    bool yes;
    if (!askYesNo("\nCompare your profile with a sample EE PhD profile?", yes) || !yes)
        return 0;

    while (true) {
        cout << "GPA (0 to 4, press Enter to skip): ";
        if (!getline(cin, answer)) return 1;
        if (answer.empty()) break;
        istringstream input(answer);
        double gpa;
        char extra;
        if (input >> gpa && !(input >> extra) && gpa >= 0 && gpa <= 4) {
            student.setGPA(gpa);
            break;
        }
        cout << "Please enter a GPA between 0 and 4.\n";
    }

    vector<IdealStudent> options;
    if (!loadOptions(options)) return 1;

    cout << "\nChoose an electrical engineering focus:\n";
    for (size_t i = 0; i < options.size(); i++)
        cout << i + 1 << ". " << options[i].getAcademicGoal() << "\n";

    int choice;
    while (true) {
        cout << "Focus (1-" << options.size() << "): ";
        if (!getline(cin, answer)) return 1;
        istringstream input(answer);
        char extra;
        if (input >> choice && !(input >> extra) && choice >= 1
            && choice <= static_cast<int>(options.size())) break;
        cout << "Please choose a number from the menu.\n";
    }

    const IdealStudent& selected = options[choice - 1];
    cout << "\nSkill checklist for " << selected.getAcademicGoal() << "\n";
    for (int i = 0; i < selected.getSkillCount(); i++) {
        string skillName = selected.getSkill(i);
        if (!askYesNo("Do you have experience with " + skillName + "?", yes)) return 1;
        if (yes) {
            Skill skill;
            skill.setName(skillName);
            if (!student.addSkill(skill)) {
                cout << "The skill list is full.\n";
                return 1;
            }
        }
    }

    ProfileAnalyzer analyzer(selected);
    analyzer.analyzeProfile(student);
    analyzer.displayRecommendations();
    return 0;
}

int main(int argc, char* argv[]) {
    string mode = argc > 1 ? argv[1] : "";
    if (mode == "--text" || !isatty(STDIN_FILENO) || !isatty(STDOUT_FILENO))
        return textMode();

    vector<IdealStudent> options;
    if (!loadOptions(options)) return 1;
    try {
        Dashboard dashboard(options);
        dashboard.run(mode == "--demo");
    } catch (const exception& error) {
        cerr << error.what() << "\nUse make text for the original prompts.\n";
        return 1;
    }
    return 0;
}
