#include <cmath>
#include "ShipData.h"

using namespace std;

// earth radius in meters and pi
const double R_EARTH = 6371000.0;
const double PI = 3.14159265358979;

// distance between two ships along the great circle, in meters
double ShipData::operator-(const ShipData& other) const
{
    double lat1 = lat * PI / 180.0;
    double lat2 = other.lat * PI / 180.0;
    double dlat = lat2 - lat1;
    double dlon = (other.lon - lon) * PI / 180.0;

    // haversine formula
    double a = sin(dlat / 2) * sin(dlat / 2) +
               cos(lat1) * cos(lat2) * sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return R_EARTH * c;
}
