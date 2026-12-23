#ifndef PAIRSHIPDATA_H
#define PAIRSHIPDATA_H

class PairShipData
{
public:
    float lonFirst;
    float latFirst;
    int speedFirst;
    int courseFirst;
    float lonSecond;
    float latSecond;
    int speedSecond;
    int courseSecond;

    float getDistance() const;
    bool operator<(PairShipData data) const;
};

#endif
