#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <string>
#include "Student.h"
#include "ResearchDatabase.h"
using namespace std;

class FileManager {
private:
    string studentFile = "data/student.csv";
    string experienceFile = "data/experiences.csv";
    string skillFile = "data/skills.csv";
    string opportunityFile = "data/opportunities.csv";
    string researchFile = "data/research.csv";

public:
    bool saveStudent(const Student& student) const;
    bool loadStudent(Student& student) const;
    bool saveResearch(const ResearchDatabase& database) const;
    bool loadResearch(ResearchDatabase& database) const;
};

#endif
