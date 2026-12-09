#include "ShipData.h"

bool ShipData::operator<(const ShipData& other) const
{
    // a record from a later moment of time is considered smaller
    return time > other.time;
}
