// One line of ship trajectory data

#pragma once

#include <string>

using namespace std;

struct ShipRecord
{
    int recordNumber;      // record number
    int shipId;            // ship id
    double latitude;       // latitude
    double longitude;      // longitude
    int speed;             // speed (knots * 10)
    int course;            // course
    int dataAge;           // data age, minutes
    string date;           // date dd.mm.yyyy
    string time;           // time hh:mm
};
