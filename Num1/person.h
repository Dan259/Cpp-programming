#ifndef PERSON_H
#define PERSON_H

#include <string>

enum PersonCategory { CHILD, TEEN, ADULT };

struct Person {
    std::string firstname;
    std::string sirname;
    int birthyear; 
    PersonCategory category;
};

int getCurrentYear();
PersonCategory getCategory(const Person& person); 
std::string fileNameByCategory(PersonCategory category);
void writePerson(const Person& person);

#endif
