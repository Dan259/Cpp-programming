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

    float operator-(ShipData other) const;
};

#endif
