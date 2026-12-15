#ifndef SHIPDATA_H
#define SHIPDATA_H

// One ship from the data file.
// operator- gives the distance to another ship in km (the great circle
// distance), so the container can use it as a "distance" between objects.
class ShipData
{
public:
    int id;
    float lat;
    float lon;
    int speed;
    int course;

    float operator-(ShipData other) const;
};

#endif
