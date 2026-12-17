#include "person.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

int main() {
    const std::string inputName = "people.txt";

    std::ifstream in(inputName);
    if (!in) {
        std::cerr << "?? ??????? ??????? ???? " << inputName << std::endl;
        return 1;
    }

    std::ofstream(fileNameByCategory(CHILD), std::ios::trunc);
    std::ofstream(fileNameByCategory(TEEN),  std::ios::trunc);
    std::ofstream(fileNameByCategory(ADULT), std::ios::trunc);

    std::string line;
    while (std::getline(in, line)) {
        if (line.empty())
            continue;

        std::istringstream iss(line);
        Person person;
        if (!(iss >> person.sirname >> person.firstname >> person.birthyear)) {
            std::cerr << "????????? ???????????? ??????: " << line << std::endl;
            continue;
        }

        person.category = getCategory(person);
        writePerson(person);   
    }

    std::cout << "??????! ??????????: children.txt, teens.txt, adults.txt" << std::endl;
    return 0;
}
