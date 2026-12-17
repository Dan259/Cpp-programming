#include "MyMath.h"
#include "MyReal.h"

const double TOL = 1e-33;                       // series stop threshold (~2^-110)
const double DBL_MAX_VALUE = 1.7976931348623157e308;

double my_exp(double x)
{
    MyReal value(x);                            // the argument as an extended number
    MyReal ln2(LN2_HI, LN2_LO);                 // ln 2 with ~106 bits

    // ---- step 1: argument reduction ----
    // ratio = x / ln2 tells how many ln2 units fit into x;
    // twos is the nearest integer (so e^x = 2^twos * e^remainder).
    MyReal ratio = value / ln2;
    double ratioD = ratio.toDouble();
    long long twos = (ratioD >= 0.0) ? (long long)(ratioD + 0.5)
                                     : (long long)(ratioD - 0.5);
    MyReal remainder = value - ln2 * MyReal((double)twos);
    // now |remainder| <= ln2 / 2 (~0.347)

    // ---- step 2: Taylor series e^r = 1 + r + r^2/2! + r^3/3! + ... ----
    // term stores r^n / n! and is updated by one multiplication:
    // r^n/n! = (r^(n-1)/(n-1)!) * r / n  (no powers or factorials needed).
    MyReal term(1.0);                           // current series term
    MyReal sum(1.0);                            // partial sum of the series
    for (int n = 1; n <= 500; n++)
    {
        term = term * remainder * MyReal(1.0 / n);
        sum = sum + term;
        double termAbs = term.hi < 0.0 ? -term.hi : term.hi;
        double sumAbs = sum.hi < 0.0 ? -sum.hi : sum.hi;
        if (termAbs == 0.0 || termAbs < TOL * sumAbs)
            break;                              // next term is below the precision limit
    }

    // ---- step 3: multiply by 2^twos ----
    // The power is built in two stages, 2^twos = 2^firstExp * 2^secondExp,
    // so that for example 2^1024 does not overflow inside one factor while
    // the final result would still fit into a double (x up to ~709.78).
    // Both stages push in the same direction, so a stage saturating at
    // inf or 0 means the true result overflows or underflows anyway.
    long long firstExp = (twos >= 0) ? (twos / 2) : -((-twos) / 2);
    long long secondExp = twos - firstExp;

    double firstPower = 1.0;
    if (firstExp >= 0)
    {
        for (long long i = 0; i < firstExp; i++)
        {
            firstPower = firstPower * 2.0;
            if (firstPower > DBL_MAX_VALUE) break;   // saturate at inf
        }
    }
    else
    {
        for (long long i = 0; i < -firstExp; i++)
        {
            firstPower = firstPower * 0.5;
            if (firstPower == 0.0) break;            // saturate at 0
        }
    }

    double secondPower = 1.0;
    if (secondExp >= 0)
    {
        for (long long i = 0; i < secondExp; i++)
        {
            secondPower = secondPower * 2.0;
            if (secondPower > DBL_MAX_VALUE) break;
        }
    }
    else
    {
        for (long long i = 0; i < -secondExp; i++)
        {
            secondPower = secondPower * 0.5;
            if (secondPower == 0.0) break;
        }
    }

    // ---- step 4: final result, rounded to double once ----
    MyReal result = sum * MyReal(firstPower);
    result = result * MyReal(secondPower);
    return result.toDouble();
}
