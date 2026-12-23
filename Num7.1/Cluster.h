#ifndef CLUSTER_H
#define CLUSTER_H

#include <vector>
#include "ShipData.h"

using namespace std;

struct PartResult
{
    double potential;
    int number;
};

double getPotential(const vector<ShipData>& points, int number);

void countPart(const vector<ShipData>& points, int from, int to, PartResult& result);

#endif
