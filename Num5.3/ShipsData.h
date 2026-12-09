#pragma once

#include <string>
#include <vector>
#include <exception>

class ShipDataException : public std::exception {
private:
    std::string message_;

public:
    ShipDataException(const std::string& msg) {
        message_ = "[Ship Data Error] " + msg;
    }

    const char* what() const noexcept override {
        return message_.c_str();
    }
};

struct ShipRecord {
    int    recordNumber;
    int    shipId;
    double latitude;
    double longitude;
    int    speed;
    int    course;
    int    age;
    std::string dateTime;

    ShipRecord() {
        recordNumber = 0;
        shipId = 0;
        latitude = 0;
        longitude = 0;
        speed = 0;
        course = 0;
        age = 0;
        dateTime = "";
    }
};


struct ProcessingStatistics {
    int totalRecords;
    int invalidRecords;
    int exceptionCount;
    int maxSpeedShipId;
    int maxSpeedValue;
    ShipRecord maxAgeRecord;
    int maxAgeValue;

    ProcessingStatistics() {
        totalRecords = 0;
        invalidRecords = 0;
        exceptionCount = 0;
        maxSpeedShipId = 0;
        maxSpeedValue = 0;
        maxAgeValue = 0;
    }
};


std::vector<std::string> readConfigFile(const std::string& configPath);

ShipRecord parseRecord(const std::string& line, int lineNum,
                       const std::string& fileName);

void processFile(const std::string& filePath, ProcessingStatistics& stats);

void printStatistics(const ProcessingStatistics& stats);
