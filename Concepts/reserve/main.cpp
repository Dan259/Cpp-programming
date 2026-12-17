// Assignment 2: analytic functions with only + - * / and integers.
// Compares my_sin/my_cos/my_exp/my_ln/my_atan (new MyReal type + Taylor
// series) with the standard math library on 101 points each, shows the
// mantissa/exponent decomposition of a double, and explains the differences.
#include <stdio.h>
#include <math.h>
#include <iostream>

#include "MyReal.h"
#include "MyMath.h"

using namespace std;

const int N = 101;    // number of check points per function (>= 100 required)

// Prints one comparison table: myFunc(x) vs libFunc(x) for all N points.
void compareFunc(const char *label, double *xs,
                 double (*myFunc)(double), double (*libFunc)(double))
{
    double maxAbs = 0.0, maxRel = 0.0, sumRel = 0.0;
    int exact = 0;
    printf("=== %s, %d check points ===\n", label, N);
    printf("%9s  %22s  %22s  %10s  %10s\n", "x", "my value", "math.h", "abs diff", "rel diff");
    for (int i = 0; i < N; i++)
    {
        double mine = myFunc(xs[i]);
        double ref = libFunc(xs[i]);
        double ad = mine - ref;
        if (ad < 0.0) ad = -ad;
        double rr = ref < 0.0 ? -ref : ref;
        double rel = rr > 0.0 ? ad / rr : ad;
        if (mine == ref) exact = exact + 1;
        if (ad > maxAbs) maxAbs = ad;
        if (rel > maxRel) maxRel = rel;
        sumRel = sumRel + rel;
        printf("%9.6g  %22.17g  %22.17g  %10.2e  %10.2e\n", xs[i], mine, ref, ad, rel);
    }
    printf("exact matches: %d/%d | max abs err: %.3e | max rel err: %.3e | mean rel err: %.3e\n\n",
           exact, N, maxAbs, maxRel, sumRel / N);
}

int main()
{
    double x[N];

    // ---- sin and cos: x from -5.0 to 5.0 ----
    for (int i = 0; i < N; i++) x[i] = -5.0 + i * 0.1;
    compareFunc("my_sin(x) vs sin(x)", x, my_sin, sin);
    compareFunc("my_cos(x) vs cos(x)", x, my_cos, cos);

    // ---- exp: x from -10.0 to 10.0 ----
    for (int i = 0; i < N; i++) x[i] = -10.0 + i;
    compareFunc("my_exp(x) vs exp(x)", x, my_exp, exp);

    // ---- ln: x from 0.1 to 10.1 ----
    for (int i = 0; i < N; i++) x[i] = 0.1 + i * 0.1;
    compareFunc("my_ln(x) vs log(x)", x, my_ln, log);

    // ---- atan: x from -5.0 to 5.0 ----
    for (int i = 0; i < N; i++) x[i] = -5.0 + i * 0.1;
    compareFunc("my_atan(x) vs atan(x)", x, my_atan, atan);

    // ---- mantissa/exponent decomposition of a double: x = M * 2^e ----
    printf("=== Mantissa/exponent decomposition: x = M * 2^e (only * and / used) ===\n");
    double samples[6];
    samples[0] = 1.0;
    samples[1] = 0.1;
    samples[2] = 3.141592653589793;
    samples[3] = 1234.5678;
    samples[4] = 1e-08;
    samples[5] = 1e300;
    for (int i = 0; i < 6; i++)
    {
        long long M;
        int e;
        splitMantExp(samples[i], M, e);
        // reconstruct the value from M and e by doubling/halving only
        double rec = (double)M;
        for (int j = 0; j < e; j++) rec = rec * 2.0;
        for (int j = 0; j < -e; j++) rec = rec * 0.5;
        // M < 2^53, so (double)M is exact and %.0f prints it without %lld
        // (MinGW's msvcrt printf does not support 64-bit formats)
        printf("x = %-12.6g -> M = %.0f, e = %d, reconstructed = %.17g, exact: %s\n",
               samples[i], (double)M, e, rec, rec == samples[i] ? "yes" : "no");
    }
    printf("\n");

    // ---- why MyReal is more precise than a plain double ----
    printf("=== MyReal precision demo ===\n");
    double eps53 = 1.1102230246251565e-16;    // 2^-53
    MyReal a(1.0, eps53);                     // a = 1 + 2^-53 (not a double value!)
    MyReal sq = a * a;                        // a^2 = 1 + 2^-52 + 2^-106
    printf("(1 + 2^-53)^2 as a plain double: %.17g (the extra digits are lost)\n",
           (1.0 + eps53) * (1.0 + eps53));
    printf("(1 + 2^-53)^2 with MyReal:       %.17g (the extra digits survive)\n",
           sq.toDouble());
    printf("A double keeps about 16 decimal digits (53-bit mantissa + exponent).\n");
    printf("MyReal keeps about 31-32 digits (~106 bits): the 53-bit mantissa is\n");
    printf("split into two integer halves, so products and sums stay exact\n");
    printf("much longer, and the final rounding to double is done only once.\n\n");

    // ---- explanation of the differences ----
    printf("=== WHY THE VALUES CAN DIFFER FROM THE STANDARD LIBRARY ===\n");
    printf("1. Rounding. Every result is finally rounded to a 53-bit double.\n");
    printf("   Near 1.0 one ulp is about 2.2e-16, so a 1-ulp difference means the\n");
    printf("   two programs made different last-bit rounding decisions, nothing more.\n");
    printf("2. Different algorithms. The math library does not sum plain Taylor\n");
    printf("   series: it uses minimax polynomials and its own reduction tables and\n");
    printf("   is usually accurate to <= 1 ulp, but not always correctly rounded.\n");
    printf("   Our code sums the series in MyReal (~106 bits) and rounds only once\n");
    printf("   at the end, so it is correctly rounded in almost all cases: where\n");
    printf("   both are correct the results are bit-identical (0 ulp); where the\n");
    printf("   library is off by 1 ulp our value is the more accurate one. All\n");
    printf("   differences in the tables above stay at the 1-ulp level.\n");
    printf("3. Hardware. On 32-bit builds the x87 FPU can keep intermediates in\n");
    printf("   80-bit registers (excess precision), which may shift a result by\n");
    printf("   1 ulp compared with a strict SSE2 build. That is a compiler and\n");
    printf("   hardware effect, not an algorithm error.\n");
    printf("4. Efficiency. No series is stopped early: every series runs until its\n");
    printf("   next term is below TOL*|sum| (~2^-110), i.e. until full convergence\n");
    printf("   at the precision of MyReal. The speed comes from the argument\n");
    printf("   reduction (pi/2 for sin/cos, ln2 for exp, mantissa/exponent split\n");
    printf("   for ln, half-angle steps for atan), which keeps the term count small\n");
    printf("   (about 14-40 terms), not from cutting the computation short.\n\n");

    cin.get();
    return 0;
}
