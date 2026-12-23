#include "ItemData.h"

bool ItemData::operator<(const ItemData& other) const
{
    return id < other.id;
}
