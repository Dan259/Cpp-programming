#ifndef PAIRSHIPDATA_H
#define PAIRSHIPDATA_H

// A pair of ships. getDistance() counts the distance between them
// along the great circle, operator< makes the priority_queue put
// the closest pairs on top of the queue.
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
