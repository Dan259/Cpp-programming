#ifndef SHIPDATA_H
#define SHIPDATA_H

// One ship from the data file:
// id, latitude, longitude, speed in knots * 10, course in degrees.
struct ShipData
{
    int id;
    float lat;
    float lon;
    int speed;
    int course;
};

#endif
