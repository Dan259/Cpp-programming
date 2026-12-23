#ifndef ITEMDATA_H
#define ITEMDATA_H

class ItemData
{
public:
    int id;
    float lat;
    float lon;
    int speed;
    int course;
    long long time;
    char port[16];

    bool operator<(const ItemData& other) const;
};

#endif
