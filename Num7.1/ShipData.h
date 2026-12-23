#ifndef SHIPDATA_H
#define SHIPDATA_H

// One ship from the data file: id, latitude, longitude, speed, course.
// operator- gives the distance to another ship in meters, because the
// coefficient b of the potential formula is given in 1/m.
class ShipData
{
public:
    int id;
    float lat;
    float lon;
    int speed;
    int course;

    double operator-(const ShipData& other) const;
};

#endif
