#ifndef DRON_DATA_TYPES_H
#define DRON_DATA_TYPES_H

#include <iostream>

class Time {
public:
    int hours, minutes, seconds;

    Time() : hours(0), minutes(0), seconds(0) {}
    Time(int h, int m, int s) : hours(h), minutes(m), seconds(s) {}

    bool operator<(const Time& other) const {
        if (hours != other.hours) return hours < other.hours;
        if (minutes != other.minutes) return minutes < other.minutes;
        return seconds < other.seconds;
    }

    bool operator>(const Time& other) const {
        return other < *this;
    }

    bool operator<=(const Time& other) const {
        return !(*this > other);
    }

    bool operator>=(const Time& other) const {
        return !(*this < other);
    }

    bool operator==(const Time& other) const {
        return hours == other.hours && minutes == other.minutes && seconds == other.seconds;
    }

    friend std::ostream& operator<<(std::ostream& os, const Time& t) {
        if (t.hours < 10) os << "0";
        os << t.hours << ":";
        if (t.minutes < 10) os << "0";
        os << t.minutes << ":";
        if (t.seconds < 10) os << "0";
        os << t.seconds;
        return os;
    }
};

class DronData {
public:
    Time time;
    double temperature;
    double depth;

    DronData() : time(), temperature(0), depth(0) {}
    DronData(Time t, double temp, double dep) : time(t), temperature(temp), depth(dep) {}

    bool operator<(const DronData& other) const {
        return this->time < other.time;
    }

    bool operator>(const DronData& other) const {
        return other < *this;
    }

    bool operator<=(const DronData& other) const {
        return !(*this > other);
    }

    bool operator>=(const DronData& other) const {
        return !(*this < other);
    }

    bool operator==(const DronData& other) const {
        return time == other.time && temperature == other.temperature && depth == other.depth;
    }

    friend std::ostream& operator<<(std::ostream& os, const DronData& d) {
        os << "[" << d.time << "] Temp: " << d.temperature << "C, Depth: " << d.depth << "m";
        return os;
    }
};

#endif
