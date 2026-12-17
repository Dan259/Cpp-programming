// Analytic functions computed with only + - * / and integers.
// Each function reduces its argument to a small range, sums a Taylor
// series in MyReal (~106 bits) until full convergence, and rounds the
// result back to double exactly once. See MyMath.cpp for details.
#ifndef MYMATH_H
#define MYMATH_H

double my_sqrt(double x);    // x must be >= 0
double my_sin(double x);
double my_cos(double x);
double my_exp(double x);
double my_ln(double x);      // x must be > 0
double my_atan(double x);

// Constants stored as (hi, lo) pairs: about 106 bits of precision.
const double PI_HI = 3.141592653589793;
const double PI_LO = 1.2246467991473532e-16;
const double LN2_HI = 0.6931471805599453;
const double LN2_LO = 2.3190468138462996e-17;

#endif // MYMATH_H
