#include <iostream>
#include "Experience.h"
using namespace std;

Experience::Experience() {}

int Experience::getId() const { return id; }
string Experience::getTitle() const { return title; }
string Experience::getOrganization() const { return organization; }
string Experience::getType() const { return type; }
string Experience::getDescription() const { return description; }

void Experience::setId(int newId) { id = newId; }

void Experience::setTitle(string newTitle) {
    title=newTitle;}

void Experience::setOrganization(string newOrganization) {
    organization=newOrganization;}

void Experience::setType(string newType) { type = newType; }

void Experience::setDescription(string newDescription) { description = newDescription; }

void Experience::displayExperience() const {
    cout << "Title: "<< title << endl;
    cout << "Organization: " << organization << endl;
    cout << "Type: " << type << endl;
    cout << "Description: " << description << endl;
}
