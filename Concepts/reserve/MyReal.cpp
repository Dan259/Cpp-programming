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

MyReal::MyReal(double v)
{
    hi = v;
    lo = 0.0;
}

MyReal::MyReal(double h, double l)
{
    hi = h;
    lo = l;
}

double MyReal::toDouble() const
{
    return hi + lo;
}

void twoSum(double a, double b, double &s, double &e)
{
    s = a + b;
    double bb = s - a;
    e = (a - (s - bb)) + (b - bb);
}

void veltkampSplit(double a, double &ahi, double &alo)
{
    double t = SPLIT * a;
    ahi = t - (t - a);
    alo = a - ahi;
}

double twoProductError(double a, double b, double p)
{
    double ahi, alo, bhi, blo;
    veltkampSplit(a, ahi, alo);
    veltkampSplit(b, bhi, blo);
    return ((ahi * bhi - p) + ahi * blo + alo * bhi) + alo * blo;
}

MyReal MyReal::operator+(const MyReal &b) const
{
    double s, e1, low, h, e2;
    twoSum(hi, b.hi, s, e1);
    low = lo + b.lo + e1;
    twoSum(s, low, h, e2);
    return MyReal(h, e2);
}

MyReal MyReal::operator-(const MyReal &b) const
{
    double s, e1, low, h, e2;
    twoSum(hi, -b.hi, s, e1);
    low = lo - b.lo + e1;
    twoSum(s, low, h, e2);
    return MyReal(h, e2);
}

MyReal MyReal::operator*(const MyReal &b) const
{
    double p = hi * b.hi;
    if (p > DBL_MAX_VALUE || p < -DBL_MAX_VALUE)
    {
        return MyReal(p, 0.0);          // overflow: the result is +-inf
    }
    if (p > 1e308 || p < -1e308)
    {
        // Danger zone close to DBL_MAX: the split product ahi*bhi could
        // overflow even when p itself is finite. Scale both operands by
        // 2^-64, multiply, scale back by 2^128 (all steps are exact).
        MyReal as(hi * 5.421010862427522e-20, lo * 5.421010862427522e-20);
        MyReal bs(b.hi * 5.421010862427522e-20, b.lo * 5.421010862427522e-20);
        MyReal ps = as * bs;
        return MyReal(ps.hi * 3.402823669209385e38, ps.lo * 3.402823669209385e38);
    }
    double err = twoProductError(hi, b.hi, p);
    double l = err + hi * b.lo + lo * b.hi + lo * b.lo;
    double h, e;
    twoSum(p, l, h, e);
    return MyReal(h, e);
}

MyReal MyReal::operator/(const MyReal &b) const
{
    // q0 is the plain double quotient; r is the remainder of a - q0*b with
    // the exact product error removed; one correction step gives ~106 bits.
    double q0 = hi / b.hi;
    double p = q0 * b.hi;
    double e = twoProductError(q0, b.hi, p);
    double r = ((hi - p) - e) + lo - q0 * b.lo;
    double corr = r / b.hi;
    double q1, e2;
    twoSum(q0, corr, q1, e2);
    return MyReal(q1, e2);
}

MyReal MyReal::negate() const
{
    return MyReal(-hi, -lo);
}

void splitMantExp(double x, long long &mantissa, int &exponent)
{
    // x must be a positive finite number.
    // Move x into [1, 2) by halving/doubling (only * and /), count steps.
    double v = x;
    int e2 = 0;
    while (v >= 2.0)
    {
        v = v * 0.5;
        e2 = e2 + 1;
    }
    while (v < 1.0)
    {
        v = v * 2.0;
        e2 = e2 - 1;
    }
    // v is in [1, 2), so v * 2^52 is an exact integer in [2^52, 2^53).
    mantissa = (long long)(v * 4503599627370496.0);
    exponent = e2 - 52;
}
