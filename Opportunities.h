#ifndef OPPORTUNITIES_H
#define OPPORTUNITIES_H

#include <string>
using namespace std;

class Opportunities {
private:
    int id = 0;
    string title;
    string organization;
    string type;
    string educationLevel;
    string requirements;
    string deadline;
    string link;
    string status = "interested";

public:
    Opportunities();
    int getId() const;
    string getTitle() const;
    string getOrganization() const;
    string getType() const;
    string getEducationLevel() const;
    string getRequirements() const;
    string getDeadline() const;
    string getLink() const;
    string getStatus() const;
    void setId(int id);
    void setTitle(string title);
    void setOrganization(string organization);
    void setType(string type);
    void setEducationLevel(string educationLevel);
    void setRequirements(string requirements);
    void setDeadline(string deadline);
    void setLink(string link);
    void setStatus(string status);
    void displayOpportunity() const;
};

#endif
