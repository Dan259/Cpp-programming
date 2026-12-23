#include <cmath>
#include "Cluster.h"

using namespace std;

// weight coefficients of the potential formula
const double A = 1.0;
const double B = 0.001;

double getPotential(const vector<ShipData>& points, int number)
{
    double sum = 0.0;
    for (int j = 0; j < (int)points.size(); j++) {
        double r = points[number] - points[j];   // distance in meters
        sum += exp(-B * r);
    }
    return A * sum;
}

void countPart(const vector<ShipData>& points, int from, int to, PartResult& result)
{
    result.potential = 0.0;
    result.number = -1;
    for (int i = from; i < to; i++) {
        double p = getPotential(points, i);
        if (p > result.potential) {
            result.potential = p;
            result.number = i;
        }
    }
}
