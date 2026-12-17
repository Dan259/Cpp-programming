// Small test example: my_exp (MyReal type + Taylor series, only + - * /
// and integers) compared with the standard exp from math.h.
// The full program with all five functions is kept in the reserve folder.
#include <stdio.h>
#include <math.h>
#include <iostream>

#include "MyReal.h"
#include "MyMath.h"

using namespace std;

int main()
{
    // ---- main table: x = -10 ... 10, step 1 (21 points) ----
    printf("=== my_exp(x) vs exp(x) ===\n");
    int exact = 0;
    double maxAbs = 0.0;
    double maxRel = 0.0;
    for (int i = 0; i <= 20; i++)
    {
        double x = -10.0 + i * 1.0;
        double mine = my_exp(x);
        double lib = exp(x);
        double absDiff = mine - lib;
        if (absDiff < 0.0) absDiff = -absDiff;
        double libAbs = lib < 0.0 ? -lib : lib;
        double relDiff = libAbs > 0.0 ? absDiff / libAbs : absDiff;
        if (mine == lib) exact = exact + 1;
        if (absDiff > maxAbs) maxAbs = absDiff;
        if (relDiff > maxRel) maxRel = relDiff;
        printf("x = %6.1f   my_exp = %22.17g   exp = %22.17g   abs = %.2e   rel = %.2e\n",
               x, mine, lib, absDiff, relDiff);
    }
    printf("exact matches: %d/21 | max abs diff: %.3e | max rel diff: %.3e\n\n",
           exact, maxAbs, maxRel);

    // ---- extreme points: overflow / underflow / edge of the double range ----
    printf("=== extreme points ===\n");
    double edges[7];
    edges[0] = 0.0;
    edges[1] = 1.0;
    edges[2] = 709.0;
    edges[3] = 709.782712893384;    // the last x with a finite exp(x)
    edges[4] = 1000.0;              // exp overflows to inf
    edges[5] = -745.0;              // the smallest denormal result
    edges[6] = -1000.0;             // underflows to 0
    for (int i = 0; i < 7; i++)
    {
        double x = edges[i];
        printf("x = %-10.6g   my_exp = %-22.17g   exp = %-22.17g\n", x, my_exp(x), exp(x));
    }

    //cin.get();
    return 0;
}
