// Implementation of my_sin, my_cos, my_exp, my_ln, my_atan, my_sqrt.
// Only + - * / and integer arithmetic are used (plus comparisons).
// Strategy: argument reduction keeps the Taylor series short (this is the
// efficiency part); every series runs until its next term is below
// TOL * |sum| (~2^-110), i.e. until full convergence - nothing is cut
// short earlier. The result is rounded to double exactly once at the end.
// Note: sin/cos keep full precision for |x| up to about 4.5e15 (2^52);
// beyond that the pi/2 reduction itself starts to lose bits.
#include "MyReal.h"
#include "MyMath.h"

const double TOL = 1e-33;                       // series stop threshold (~2^-110)
const double DBL_MAX_VALUE = 1.7976931348623157e308;

// Newton's method for the square root of MyReal a with 1 <= a < 8:
// y_{n+1} = (y_n + a / y_n) / 2 converges quadratically.
MyReal sqrtCore(const MyReal &a)
{
    MyReal y = MyReal(1.0) + (a - MyReal(1.0)) * MyReal(0.5);   // y0 = (a+1)/2
    for (int i = 0; i < 80; i++)
    {
        MyReal yn = (y + a / y) * MyReal(0.5);
        MyReal d = yn - y;
        double ad = d.hi < 0.0 ? -d.hi : d.hi;
        double ay = yn.hi < 0.0 ? -yn.hi : yn.hi;
        y = yn;
        if (ad == 0.0 || ad < TOL * ay)
        {
            break;
        }
    }
    return y;
}

double my_sqrt(double x)
{
    // x must be >= 0.
    if (x == 0.0)
    {
        return 0.0;
    }
    // Scale x into [1, 4) with exact powers of two: x = v * 2^s, s even.
    double v = x;
    int s = 0;
    while (v >= 4.0)
    {
        v = v * 0.25;
        s = s + 2;
    }
    while (v < 1.0)
    {
        v = v * 4.0;
        s = s - 2;
    }
    // sqrt(x) = sqrt(v) * 2^(s/2); the factor 2^m is applied by doubling
    // (m > 0) or halving (m < 0), using only + and *.
    MyReal r = sqrtCore(MyReal(v));
    int m = s / 2;
    if (m > 0)
    {
        for (int i = 0; i < m; i++)
        {
            r = r + r;
        }
    }
    else if (m < 0)
    {
        for (int i = 0; i < -m; i++)
        {
            r = r * MyReal(0.5);
        }
    }
    return r.toDouble();
}

// Common part of my_sin and my_cos: reduce x by multiples of pi/2 to r with
// |r| <= pi/4, sum the Taylor series of sin(r) and cos(r) in MyReal, then
// pick the right combination by the quadrant k mod 4.
void sinCosReduce(double x, double &sinResult, double &cosResult)
{
    MyReal X(x);
    MyReal quarter(PI_HI / 2.0, PI_LO / 2.0);    // pi/2, halving is exact
    // k = round(x / (pi/2))
    double qd = (X / quarter).toDouble();
    long long k = (qd >= 0.0) ? (long long)(qd + 0.5) : (long long)(qd - 0.5);
    // r = x - k * pi/2, computed in MyReal so the cancellation stays exact
    MyReal r = X - quarter * MyReal((double)k);
    // Taylor series: sin(r) = r - r^3/3! + r^5/5! - ...
    MyReal r2 = r * r;
    MyReal sinTerm = r;
    MyReal sinSum = r;
    for (int n = 1; n <= 300; n++)
    {
        sinTerm = sinTerm * r2 * MyReal(-1.0 / ((2.0 * n) * (2.0 * n + 1.0)));
        sinSum = sinSum + sinTerm;
        double at = sinTerm.hi < 0.0 ? -sinTerm.hi : sinTerm.hi;
        double asum = sinSum.hi < 0.0 ? -sinSum.hi : sinSum.hi;
        if (at == 0.0 || at < TOL * asum)
        {
            break;
        }
    }
    // Taylor series: cos(r) = 1 - r^2/2! + r^4/4! - ...
    MyReal cosTerm(1.0);
    MyReal cosSum(1.0);
    for (int n = 1; n <= 300; n++)
    {
        cosTerm = cosTerm * r2 * MyReal(-1.0 / ((2.0 * n - 1.0) * (2.0 * n)));
        cosSum = cosSum + cosTerm;
        double at = cosTerm.hi < 0.0 ? -cosTerm.hi : cosTerm.hi;
        double asum = cosSum.hi < 0.0 ? -cosSum.hi : cosSum.hi;
        if (at == 0.0 || at < TOL * asum)
        {
            break;
        }
    }
    double sr = sinSum.toDouble();
    double cr = cosSum.toDouble();
    // quadrant mapping: sin/cos of (r + k*pi/2)
    int kk = (int)(((k % 4) + 4) % 4);
    if (kk == 0)
    {
        sinResult = sr;   cosResult = cr;
    }
    else if (kk == 1)
    {
        sinResult = cr;   cosResult = -sr;
    }
    else if (kk == 2)
    {
        sinResult = -sr;  cosResult = -cr;
    }
    else
    {
        sinResult = -cr;  cosResult = sr;
    }
}

double my_sin(double x)
{
    double s, c;
    sinCosReduce(x, s, c);
    return s;
}

double my_cos(double x)
{
    double s, c;
    sinCosReduce(x, s, c);
    return c;
}

double my_exp(double x)
{
    MyReal X(x);
    MyReal ln2(LN2_HI, LN2_LO);
    // k = round(x / ln2), r = x - k*ln2 with |r| <= ln2/2;
    // exp(x) = 2^k * exp(r).
    double qd = (X / ln2).toDouble();
    long long k = (qd >= 0.0) ? (long long)(qd + 0.5) : (long long)(qd - 0.5);
    MyReal r = X - ln2 * MyReal((double)k);
    // Taylor series: exp(r) = 1 + r + r^2/2! + r^3/3! + ...
    MyReal term(1.0);
    MyReal sum(1.0);
    for (int n = 1; n <= 500; n++)
    {
        term = term * r * MyReal(1.0 / n);
        sum = sum + term;
        double at = term.hi < 0.0 ? -term.hi : term.hi;
        double asum = sum.hi < 0.0 ? -sum.hi : sum.hi;
        if (at == 0.0 || at < TOL * asum)
        {
            break;
        }
    }
    // Multiply by 2^k as (2^k1) * (2^k2) in two stages, each power built by
    // repeated multiplication (only *). The loops stop when the power
    // saturates at inf or 0 - then the true result overflows anyway.
    long long k1 = (k >= 0) ? (k / 2) : -((-k) / 2);
    long long k2 = k - k1;
    double p1 = 1.0;
    if (k1 >= 0)
    {
        for (long long i = 0; i < k1; i++)
        {
            p1 = p1 * 2.0;
            if (p1 > DBL_MAX_VALUE) break;
        }
    }
    else
    {
        for (long long i = 0; i < -k1; i++)
        {
            p1 = p1 * 0.5;
            if (p1 == 0.0) break;
        }
    }
    double p2 = 1.0;
    if (k2 >= 0)
    {
        for (long long i = 0; i < k2; i++)
        {
            p2 = p2 * 2.0;
            if (p2 > DBL_MAX_VALUE) break;
        }
    }
    else
    {
        for (long long i = 0; i < -k2; i++)
        {
            p2 = p2 * 0.5;
            if (p2 == 0.0) break;
        }
    }
    MyReal res = sum * MyReal(p1);
    res = res * MyReal(p2);
    return res.toDouble();
}

double my_ln(double x)
{
    // x must be a positive finite number.
    // Step 1: split x = M * 2^e with integer mantissa M in [2^52, 2^53).
    long long M;
    int e;
    splitMantExp(x, M, e);
    // Step 2: u = M / 2^52 is in [1, 2); ln(x) = ln(u) + (e + 52) * ln(2).
    MyReal u((double)M / 4503599627370496.0);
    // Step 3: ln(u) = 2*atanh(y) with y = (u-1)/(u+1) in [0, 1/3):
    // ln(u) = 2*(y + y^3/3 + y^5/5 + ...), converges fast for small y.
    MyReal y = (u - MyReal(1.0)) / (u + MyReal(1.0));
    MyReal y2 = y * y;
    MyReal term = y;
    MyReal sum = y;
    for (int n = 1; n <= 500; n++)
    {
        term = term * y2 * MyReal((2.0 * n - 1.0) / (2.0 * n + 1.0));
        sum = sum + term;
        double at = term.hi < 0.0 ? -term.hi : term.hi;
        double asum = sum.hi < 0.0 ? -sum.hi : sum.hi;
        if (at == 0.0 || at < TOL * asum)
        {
            break;
        }
    }
    MyReal ln2(LN2_HI, LN2_LO);
    MyReal res = MyReal(2.0) * sum + ln2 * MyReal((double)(e + 52));
    return res.toDouble();
}

double my_atan(double x)
{
    MyReal v(x);
    double sign = 1.0;
    if (v.hi < 0.0)
    {
        sign = -1.0;
        v = v.negate();                       // atan(-x) = -atan(x)
    }
    int inverted = 0;
    if (v.hi > 1.0)
    {
        v = MyReal(1.0) / v;                  // atan(x) = pi/2 - atan(1/x)
        inverted = 1;
    }
    // Half-angle reduction: atan(v) = 2*atan(v / (1 + sqrt(1 + v^2))).
    // Each step roughly halves v, so the series below needs few terms.
    int k = 0;
    while (v.hi > 0.0625)
    {
        MyReal s = sqrtCore(MyReal(1.0) + v * v);
        v = v / (MyReal(1.0) + s);
        k = k + 1;
    }
    // Taylor series: atan(v) = v - v^3/3 + v^5/5 - ...
    MyReal v2 = v * v;
    MyReal term = v;
    MyReal sum = v;
    for (int n = 1; n <= 500; n++)
    {
        term = term * v2 * MyReal(-1.0 * (2.0 * n - 1.0) / (2.0 * n + 1.0));
        sum = sum + term;
        double at = term.hi < 0.0 ? -term.hi : term.hi;
        double asum = sum.hi < 0.0 ? -sum.hi : sum.hi;
        if (at == 0.0 || at < TOL * asum)
        {
            break;
        }
    }
    // Undo the k halvings: add sum to itself k times (only +).
    for (int i = 0; i < k; i++)
    {
        sum = sum + sum;
    }
    MyReal res;
    if (inverted)
    {
        MyReal quarter(PI_HI / 2.0, PI_LO / 2.0);
        res = quarter - sum;                  // pi/2 - atan(1/x)
    }
    else
    {
        res = sum;
    }
    if (sign < 0.0)
    {
        res = res.negate();
    }
    return res.toDouble();
}
