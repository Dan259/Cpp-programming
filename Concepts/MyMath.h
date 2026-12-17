// Analytic function exp computed with only + - * / and integers.
// The argument is reduced by ln2, a Taylor series is summed in MyReal
// (~106 bits) until full convergence, and the result is multiplied by 2^k.
// See MyMath.cpp for the step-by-step explanation.
#ifndef MYMATH_H
#define MYMATH_H

double my_exp(double x);

// ln 2 stored as a (hi, lo) pair: about 106 bits of precision instead of 53.
const double LN2_HI = 0.6931471805599453;
const double LN2_LO = 2.3190468138462996e-17;

#endif // MYMATH_H
