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
    MyReal(double v);
    MyReal(double h, double l);

    double toDouble() const;    // round the extended value back to double

    MyReal operator+(const MyReal &b) const;
    MyReal operator-(const MyReal &b) const;
    MyReal operator*(const MyReal &b) const;
    MyReal operator/(const MyReal &b) const;

    MyReal negate() const;
};

// Two-sum: a + b = s + e exactly (Knuth).
void twoSum(double a, double b, double &s, double &e);

// Veltkamp split: cut the 53-bit mantissa of a into two integer halves.
void veltkampSplit(double a, double &ahi, double &alo);

// Exact error of the product: a * b = p + twoProductError(a, b, p).
double twoProductError(double a, double b, double p);

// Decompose a positive finite double into an integer mantissa and a binary
// exponent: x = mantissa * 2^exponent, mantissa in [2^52, 2^53).
// Uses only * and /.
void splitMantExp(double x, long long &mantissa, int &exponent);

#endif // MYREAL_H
