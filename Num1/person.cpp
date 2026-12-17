#include "person.h"

#include <ctime>
#include <fstream>
#include <iostream>

int getCurrentYear() {
    std::time_t now = std::time(nullptr);
    std::tm* local = std::localtime(&now);
    return local->tm_year + 1900;
}

PersonCategory getCategory(const Person& person) {
    int age = getCurrentYear() - person.birthyear;

    if (age <= 12)         
        return CHILD;
    if (age <= 18)           
        return TEEN;
    return ADULT;           
}

std::string fileNameByCategory(PersonCategory category) {
    switch (category) {
        case CHILD: return "children.txt";
        case TEEN:  return "teens.txt";
        case ADULT: return "adults.txt";
    }
    return "unknown.txt"; 
}

void writePerson(const Person& person) {
    std::ofstream out(fileNameByCategory(person.category), std::ios::app);
    if (!out) {
        std::cerr << "?? ??????? ??????? ???? ??? ??????!" << std::endl;
        return;
    }
    out << person.sirname << ' ' << person.firstname << ' '
        << person.birthyear << '\n';
}
