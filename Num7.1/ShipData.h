#ifndef SHIPDATA_H
#define SHIPDATA_H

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
