// MyReal - new data type: extended-precision real number.
// The 53-bit mantissa of a double is split into two integer halves
// (Veltkamp split), and a value is stored as a pair (hi, lo):
// value = hi + lo with about 106 bits (~31-32 decimal digits) of
// precision instead of 53 bits (~16 digits) of a plain double.
// All operations below use only + - * / and integer arithmetic.
#ifndef MYREAL_H
#define MYREAL_H

class MyReal
{
public:
    double hi;   // main part of the value
    double lo;   // correction part (|lo| <= ulp(hi)/2)

    MyReal();
    MyReal(double value);
    MyReal(double high, double low);

    double toDouble() const;    // round the extended value back to double

    MyReal operator+(const MyReal &other) const;
    MyReal operator-(const MyReal &other) const;
    MyReal operator*(const MyReal &other) const;
    MyReal operator/(const MyReal &other) const;

    MyReal negate() const;
};

// Two-sum: first + second = sum + rest exactly (Knuth).
void twoSum(double first, double second, double &sum, double &rest);

// Veltkamp split: cut the 53-bit mantissa of value into two integer halves.
void veltkampSplit(double value, double &highPart, double &lowPart);

// Exact error of the product: first * second = product + twoProductError(...).
double twoProductError(double first, double second, double product);

#endif // MYREAL_H
