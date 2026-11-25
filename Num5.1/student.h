#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <iostream>

class BirthDate {
public:
    int day, month, year;

    BirthDate();
    BirthDate(int d, int m, int y);

    bool operator<(const BirthDate& other) const;
    bool operator>(const BirthDate& other) const;
    bool operator<=(const BirthDate& other) const;
    bool operator>=(const BirthDate& other) const;
    bool operator==(const BirthDate& other) const;

    friend std::ostream& operator<<(std::ostream& os, const BirthDate& bd);
};

struct Student {
    std::string name;
    BirthDate birthDate;
    int height;
    double mass;
};

#endif
