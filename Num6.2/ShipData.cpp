#include "ShipData.h"

bool ShipData::operator<(const ShipData& other) const
{
    return time > other.time;
}
