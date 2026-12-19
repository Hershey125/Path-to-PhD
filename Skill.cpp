#include <iostream>
using namespace std;
#include "Skill.h"

Skill::Skill() {}

string Skill::getName() const { return name; }
void Skill::setName(string newName) { name = newName; }
