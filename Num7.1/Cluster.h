#ifndef CLUSTER_H
#define CLUSTER_H

#include <vector>
#include "ShipData.h"

using namespace std;

// Result of one thread: the biggest potential of its part of the array
// and the number of the point with this potential.
struct PartResult
{
    double potential;
    int number;
};

// potential of the point with the given number:
// P = a * sum of exp(-b * r) over all points of the array,
// where r is the distance to the point in meters
double getPotential(const vector<ShipData>& points, int number);

// counts the potentials of the points of the part [from, to) of the array
// and remembers the biggest potential of this part
void countPart(const vector<ShipData>& points, int from, int to, PartResult& result);

#endif
