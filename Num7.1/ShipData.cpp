#include <cmath>
#include "ShipData.h"

using namespace std;

const double R_EARTH = 6371000.0;
const double PI = 3.14159265358979;

double ShipData::operator-(const ShipData& other) const
{
    double lat1 = lat * PI / 180.0;
    double lat2 = other.lat * PI / 180.0;
    double dlat = lat2 - lat1;
    double dlon = (other.lon - lon) * PI / 180.0;

    double a = sin(dlat / 2) * sin(dlat / 2) +
               cos(lat1) * cos(lat2) * sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return R_EARTH * c;
}
