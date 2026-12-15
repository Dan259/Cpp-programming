#include <cmath>
#include "PairShipData.h"

using namespace std;

// earth radius in km and pi
const double R_EARTH = 6371.0;
const double PI = 3.14159265358979;

// distance between the two ships along the great circle, in km
float PairShipData::getDistance() const
{
    double lat1 = latFirst * PI / 180.0;
    double lat2 = latSecond * PI / 180.0;
    double dlat = lat2 - lat1;
    double dlon = (lonSecond - lonFirst) * PI / 180.0;

    // haversine formula
    double a = sin(dlat / 2) * sin(dlat / 2) +
               cos(lat1) * cos(lat2) * sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return (float)(R_EARTH * c);
}

bool PairShipData::operator<(PairShipData data) const
{
    // a pair with a smaller distance is a bigger element,
    // so the closest pair stays on top of the queue
    return getDistance() > data.getDistance();
}
