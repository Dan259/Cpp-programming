#include <cmath>
#include "PairShipData.h"

using namespace std;

const double R_EARTH = 6371.0;
const double PI = 3.14159265358979;

float PairShipData::getDistance() const
{
    double lat1 = latFirst * PI / 180.0;
    double lat2 = latSecond * PI / 180.0;
    double dlat = lat2 - lat1;
    double dlon = (lonSecond - lonFirst) * PI / 180.0;

    double a = sin(dlat / 2) * sin(dlat / 2) +
               cos(lat1) * cos(lat2) * sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return (float)(R_EARTH * c);
}

bool PairShipData::operator<(PairShipData data) const
{
    return getDistance() > data.getDistance();
}
