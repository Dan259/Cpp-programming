#include "student.h"

BirthDate::BirthDate() : day(1), month(1), year(1900) {}
BirthDate::BirthDate(int d, int m, int y) : day(d), month(m), year(y) {}

bool BirthDate::operator<(const BirthDate& other) const {
    if (year != other.year) return year < other.year;
    if (month != other.month) return month < other.month;
    return day < other.day;
}

bool BirthDate::operator>(const BirthDate& other) const {
    return other < *this;
}

bool BirthDate::operator<=(const BirthDate& other) const {
    return !(*this > other);
}

bool BirthDate::operator>=(const BirthDate& other) const {
    return !(*this < other);
}

bool BirthDate::operator==(const BirthDate& other) const {
    return day == other.day && month == other.month && year == other.year;
}

std::ostream& operator<<(std::ostream& os, const BirthDate& bd) {
    if (bd.day < 10) os << "0";
    os << bd.day << ".";
    if (bd.month < 10) os << "0";
    os << bd.month << ".";
    os << bd.year;
    return os;
}
