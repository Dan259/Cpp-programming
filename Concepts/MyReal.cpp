// Implementation of the MyReal extended-precision type.
// Only + - * / and integer arithmetic are used.
#include "MyReal.h"

const double SPLIT = 134217729.0;              // 2^27 + 1 for Veltkamp split
const double DBL_MAX_VALUE = 1.7976931348623157e308;

MyReal::MyReal()
{
    hi = 0.0;
    lo = 0.0;
}

MyReal::MyReal(double value)
{
    hi = value;
    lo = 0.0;
}

MyReal::MyReal(double high, double low)
{
    hi = high;
    lo = low;
}

double MyReal::toDouble() const
{
    return hi + lo;
}

void twoSum(double first, double second, double &sum, double &rest)
{
    sum = first + second;
    double secondPart = sum - first;
    rest = (first - (sum - secondPart)) + (second - secondPart);
}

void veltkampSplit(double value, double &highPart, double &lowPart)
{
    double product = SPLIT * value;
    highPart = product - (product - value);
    lowPart = value - highPart;
}

double twoProductError(double first, double second, double product)
{
    double high1, low1, high2, low2;
    veltkampSplit(first, high1, low1);
    veltkampSplit(second, high2, low2);
    return ((high1 * high2 - product) + high1 * low2 + low1 * high2) + low1 * low2;
}

MyReal MyReal::operator+(const MyReal &other) const
{
    double sumHi, sumRest, lowTotal, total, totalRest;
    twoSum(hi, other.hi, sumHi, sumRest);
    lowTotal = lo + other.lo + sumRest;
    twoSum(sumHi, lowTotal, total, totalRest);
    return MyReal(total, totalRest);
}

MyReal MyReal::operator-(const MyReal &other) const
{
    double sumHi, sumRest, lowTotal, total, totalRest;
    twoSum(hi, -other.hi, sumHi, sumRest);
    lowTotal = lo - other.lo + sumRest;
    twoSum(sumHi, lowTotal, total, totalRest);
    return MyReal(total, totalRest);
}

MyReal MyReal::operator*(const MyReal &other) const
{
    double highProduct = hi * other.hi;
    if (highProduct > DBL_MAX_VALUE || highProduct < -DBL_MAX_VALUE)
    {
        return MyReal(highProduct, 0.0);      // overflow: the result is +-inf
    }
    if (highProduct > 1e308 || highProduct < -1e308)
    {
        // Danger zone close to DBL_MAX: the split product high1*high2 could
        // overflow even when highProduct itself is finite. Scale both operands
        // by 2^-64, multiply, scale back by 2^128 (all steps are exact).
        MyReal smallFirst(hi * 5.421010862427522e-20, lo * 5.421010862427522e-20);
        MyReal smallOther(other.hi * 5.421010862427522e-20, other.lo * 5.421010862427522e-20);
        MyReal smallProduct = smallFirst * smallOther;
        return MyReal(smallProduct.hi * 3.402823669209385e38, smallProduct.lo * 3.402823669209385e38);
    }
    double productError = twoProductError(hi, other.hi, highProduct);
    double lowTotal = productError + hi * other.lo + lo * other.hi + lo * other.lo;
    double total, totalRest;
    twoSum(highProduct, lowTotal, total, totalRest);
    return MyReal(total, totalRest);
}

MyReal MyReal::operator/(const MyReal &other) const
{
    // guess is the plain double quotient; remainder is a - guess*b with the
    // exact product error removed; one correction step gives ~106 bits.
    double guess = hi / other.hi;
    double guessProduct = guess * other.hi;
    double productError = twoProductError(guess, other.hi, guessProduct);
    double remainder = ((hi - guessProduct) - productError) + lo - guess * other.lo;
    double correction = remainder / other.hi;
    double total, totalRest;
    twoSum(guess, correction, total, totalRest);
    return MyReal(total, totalRest);
}

MyReal MyReal::negate() const
{
    return MyReal(-hi, -lo);
}
