#include "MyMath.h"
#include "MyReal.h"

const double TOL = 1e-33;
const double DBL_MAX_VALUE = 1.7976931348623157e308;

double my_exp(double x)
{
    MyReal value(x);
    MyReal ln2(LN2_HI, LN2_LO);

    MyReal ratio = value / ln2;
    double ratioD = ratio.toDouble();
    long long twos = (ratioD >= 0.0) ? (long long)(ratioD + 0.5)
                                     : (long long)(ratioD - 0.5);
    MyReal remainder = value - ln2 * MyReal((double)twos);

    MyReal term(1.0);
    MyReal sum(1.0);
    for (int n = 1; n <= 500; n++)
    {
        term = term * remainder * MyReal(1.0 / n);
        sum = sum + term;
        double termAbs = term.hi < 0.0 ? -term.hi : term.hi;
        double sumAbs = sum.hi < 0.0 ? -sum.hi : sum.hi;
        if (termAbs == 0.0 || termAbs < TOL * sumAbs)
            break;
    }

    long long firstExp = (twos >= 0) ? (twos / 2) : -((-twos) / 2);
    long long secondExp = twos - firstExp;

    double firstPower = 1.0;
    if (firstExp >= 0)
    {
        for (long long i = 0; i < firstExp; i++)
        {
            firstPower = firstPower * 2.0;
            if (firstPower > DBL_MAX_VALUE) break;
        }
    }
    else
    {
        for (long long i = 0; i < -firstExp; i++)
        {
            firstPower = firstPower * 0.5;
            if (firstPower == 0.0) break;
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

    MyReal result = sum * MyReal(firstPower);
    result = result * MyReal(secondPower);
    return result.toDouble();
}
