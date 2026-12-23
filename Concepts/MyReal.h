#ifndef MYREAL_H
#define MYREAL_H

class MyReal
{
public:
    double hi;
    double lo;

    MyReal();
    MyReal(double value);
    MyReal(double high, double low);

    double toDouble() const;

    MyReal operator+(const MyReal &other) const;
    MyReal operator-(const MyReal &other) const;
    MyReal operator*(const MyReal &other) const;
    MyReal operator/(const MyReal &other) const;

    MyReal negate() const;
};

void twoSum(double first, double second, double &sum, double &rest);

void veltkampSplit(double value, double &highPart, double &lowPart);

double twoProductError(double first, double second, double product);

#endif // MYREAL_H
