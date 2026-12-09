#ifndef SHIPDATA_H
#define SHIPDATA_H

// One point of the ship trajectory.
// time is stored as a number yyyymmddhhmm, so later moments
// are bigger numbers, and operator< makes the set sort
// the points from the newest moment to the oldest one.
class ShipData
{
public:
    float lon;
    float lat;
    int speed;
    int course;
    long long time;
    char dateTime[20];

    bool operator<(const ShipData& other) const;
};

#endif
