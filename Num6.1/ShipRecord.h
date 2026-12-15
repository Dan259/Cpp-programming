#pragma once

#include <string>

using namespace std;

struct ShipRecord
{
    int recordNumber;
    int shipId;
    double latitude;
    double longitude;
    int speed;
    int course;
    int dataAge;
    string date;
    string time;
};
