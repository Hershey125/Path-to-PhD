#ifndef SKILL_H
#define SKILL_H

#include <string>
using namespace std;

class Skill {
private:
    int id = 0;
    string name;
    string category;
    string level;
    int experienceId = 0;

public:
    Skill();
    int getId() const;
    string getName() const;
    string getCategory() const;
    string getLevel() const;
    int getExperienceId() const;
    void setId(int id);
    void setName(string name);
    void setCategory(string category);
    void setLevel(string level);
    void setExperienceId(int experienceId);
    void displaySkill() const;
};

#endif
