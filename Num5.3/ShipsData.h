#pragma once
// ============================================================================
//  Task 5 Part 3 — Exception Handling
//  ShipsData.h — header file with declarations
// ============================================================================

#include <string>
#include <vector>
#include <exception>

// ---------------------------------------------------------------------------
//  Custom exception class — derived from std::exception
// ---------------------------------------------------------------------------
class ShipDataException : public std::exception {
private:
    std::string message_;   // error message string

public:
    // Constructor — takes an error description
    ShipDataException(const std::string& msg) {
        message_ = "[Ship Data Error] " + msg;
    }

    // Override the virtual what() function (must be noexcept in C++17)
    const char* what() const noexcept override {
        return message_.c_str();
    }
};

// ---------------------------------------------------------------------------
//  Trajectory data record structure
// ---------------------------------------------------------------------------
struct ShipRecord {
    int    recordNumber;      // 1. Record number
    int    shipId;            // 2. Ship ID
    double latitude;          // 3. Latitude   (-90 .. 90)
    double longitude;         // 4. Longitude  (-180 .. 180)
    int    speed;             // 5. Speed * 10 (up to 400)
    int    course;            // 6. Course (0 .. 359)
    int    age;               // 7. Data age in minutes
    std::string dateTime;     // 8. Date and time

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

// ---------------------------------------------------------------------------
//  Statistics accumulation structure
// ---------------------------------------------------------------------------
struct ProcessingStatistics {
    int totalRecords;         // total valid records
    int invalidRecords;       // number of invalid records
    int exceptionCount;       // number of exceptions thrown
    int maxSpeedShipId;       // ship ID with maximum speed
    int maxSpeedValue;        // maximum speed (stored * 10)
    ShipRecord maxAgeRecord;  // record with maximum age
    int maxAgeValue;          // maximum data age

    ProcessingStatistics() {
        totalRecords = 0;
        invalidRecords = 0;
        exceptionCount = 0;
        maxSpeedShipId = 0;
        maxSpeedValue = 0;
        maxAgeValue = 0;
    }
};

// ---------------------------------------------------------------------------
//  Function declarations
// ---------------------------------------------------------------------------

/**
 * Reads the configuration file and returns a list of data file paths.
 */
std::vector<std::string> readConfigFile(const std::string& configPath);

/**
 * Parses one line of ship data and validates values.
 * Throws ShipDataException on any error.
 */
ShipRecord parseRecord(const std::string& line, int lineNum,
                       const std::string& fileName);

/**
 * Processes a single data file, accumulating statistics.
 */
void processFile(const std::string& filePath, ProcessingStatistics& stats);

/**
 * Prints the final statistics to the console.
 */
void printStatistics(const ProcessingStatistics& stats);
