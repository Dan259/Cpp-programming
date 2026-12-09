#ifndef SHIPDATA_H
#define SHIPDATA_H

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
