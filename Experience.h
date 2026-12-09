#ifndef EXPERIENCE_H
#define EXPERIENCE_H

#include <string>
using namespace std;

class Experience {
private:
    int id = 0;
    string title;
    string organization;
    string type;
    string description;

public:
    Experience();
    int getId() const;
    string getTitle() const;
    string getOrganization() const;
    string getType() const;
    string getDescription() const;
    void setId(int id);
    void setTitle(string title);
    void setOrganization(string organization);
    void setType(string type);
    void setDescription(string description);
    void displayExperience() const;
};

#endif
