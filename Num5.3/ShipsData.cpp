// ============================================================================
//  Task 5 Part 3 — Exception Handling
//  ShipsData.cpp — implementation of all functions
//  Author: student learning C++
// ============================================================================

#include "ShipsData.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cassert>
#include <cstdio>       // for sprintf, printf
#include <cstdlib>      // for atof
#include <cstring>

using namespace std;

// ========================== readConfigFile ==================================
/**
 * Reads the configuration file (list of data files).
 * Lines starting with '#' are comments (skipped).
 * Empty lines are skipped.
 * Returns a vector of file names.
 */
vector<string> readConfigFile(const string& configPath) {
    ifstream ifs(configPath);
    if (!ifs.is_open()) {
        char msg[512];
        sprintf(msg, "Cannot open configuration file: %s", configPath.c_str());
        throw ShipDataException(msg);
    }

    vector<string> result;
    string line;
    int lineNumber = 0;

    while (getline(ifs, line)) {
        lineNumber++;

        // ----- remove leading whitespace -----
        int start = 0;
        while (start < (int)line.length() && (line[start] == ' ' || line[start] == '\t' || line[start] == '\r' || line[start] == '\n')) {
            start++;
        }

        // ----- remove trailing whitespace -----
        int end = (int)line.length() - 1;
        while (end >= start && (line[end] == ' ' || line[end] == '\t' || line[end] == '\r' || line[end] == '\n')) {
            end--;
        }

        // if the line is empty after trimming — skip it
        if (start > end) continue;

        // take the trimmed substring
        line = line.substr(start, end - start + 1);

        // skip empty and comment lines
        if (line.length() == 0) continue;
        if (line[0] == '#') continue;

        // add to result
        result.push_back(line);
    }

    ifs.close();   // close the file manually

    if (result.size() == 0) {
        throw ShipDataException("Empty file list — check the configuration file");
    }

    return result;
}

// ========================== isValidDateTime ==================================
/**
 * Validates a string in DD.MM.YYYY HH:MM format.
 * (exactly 16 characters, digits at correct positions, valid date/time ranges)
 */
bool isValidDateTime(const string& dt) {
    if (dt.length() != 16) return false;

    // check that characters are digits or separators
    if ((int)dt[0] < '0' || (int)dt[0] > '9') return false;
    if ((int)dt[1] < '0' || (int)dt[1] > '9') return false;
    if (dt[2] != '.') return false;
    if ((int)dt[3] < '0' || (int)dt[3] > '9') return false;
    if ((int)dt[4] < '0' || (int)dt[4] > '9') return false;
    if (dt[5] != '.') return false;
    // year — 4 digits
    for (int i = 6; i <= 9; i++) {
        if ((int)dt[i] < '0' || (int)dt[i] > '9') return false;
    }
    if (dt[10] != ' ') return false;
    if ((int)dt[11] < '0' || (int)dt[11] > '9') return false;
    if ((int)dt[12] < '0' || (int)dt[12] > '9') return false;
    if (dt[13] != ':') return false;
    if ((int)dt[14] < '0' || (int)dt[14] > '9') return false;
    if ((int)dt[15] < '0' || (int)dt[15] > '9') return false;

    // check numeric ranges
    int day = (dt[0] - '0') * 10 + (dt[1] - '0');
    int month = (dt[3] - '0') * 10 + (dt[4] - '0');
    int year = 0;
    for (int i = 6; i <= 9; i++) {
        year = year * 10 + (dt[i] - '0');
    }
    int hour = (dt[11] - '0') * 10 + (dt[12] - '0');
    int minute = (dt[14] - '0') * 10 + (dt[15] - '0');

    if (day < 1 || day > 31) return false;
    if (month < 1 || month > 12) return false;
    if (year <= 0) return false;
    if (hour < 0 || hour > 23) return false;
    if (minute < 0 || minute > 59) return false;

    return true;
}

// ========================== toInt (helper) ==================================
/**
 * Converts a string to int. Throws an exception on error.
 */
static int toInt(const string& s, const string& fieldName, int lineNum, const string& fileName) {
    if (s.length() == 0) {
        char msg[512];
        sprintf(msg, "%s, line #%d: %s is not specified", fileName.c_str(), lineNum, fieldName.c_str());
        throw ShipDataException(msg);
    }
    try {
        int val = stoi(s);
        return val;
    }
    catch (exception& e) {
        char msg[512];
        sprintf(msg, "%s, line #%d: invalid value for %s (error: %s)",
                fileName.c_str(), lineNum, fieldName.c_str(), e.what());
        throw ShipDataException(msg);
    }
}

// ========================== toDouble (helper) ===============================
/**
 * Converts a string to double. Throws an exception on error.
 */
static double toDouble(const string& s, const string& fieldName, int lineNum, const string& fileName) {
    if (s.length() == 0) {
        char msg[512];
        sprintf(msg, "%s, line #%d: %s is not specified", fileName.c_str(), lineNum, fieldName.c_str());
        throw ShipDataException(msg);
    }
    try {
        double val = stod(s);
        return val;
    }
    catch (exception& e) {
        char msg[512];
        sprintf(msg, "%s, line #%d: invalid value for %s (error: %s)",
                fileName.c_str(), lineNum, fieldName.c_str(), e.what());
        throw ShipDataException(msg);
    }
}

// ========================== parseRecord =====================================
/**
 * Parses one ship data line.
 * Line format:  recordId  lat  lon  speed  course  age  date  time
 * (9 space-separated tokens)
 * Validates all fields and throws ShipDataException on error.
 */
ShipRecord parseRecord(const string& line, int lineNum, const string& fileName) {
    ShipRecord rec;

    // Split the line into tokens (by whitespace)
    istringstream iss(line);
    string token;
    vector<string> tokens;

    while (iss >> token) {
        tokens.push_back(token);
    }

    // --- Check: exactly 9 fields ---
    if (tokens.size() != 9) {
        char msg[512];
        sprintf(msg, "%s, line #%d: expected 9 fields, found %d",
                fileName.c_str(), lineNum, (int)tokens.size());
        throw ShipDataException(msg);
    }

    // --- Read numeric fields ---
    rec.recordNumber = toInt(tokens[0], "record number", lineNum, fileName);
    assert(rec.recordNumber >= 0);

    rec.shipId = toInt(tokens[1], "ship ID", lineNum, fileName);
    assert(rec.shipId >= 0);

    rec.latitude = toDouble(tokens[2], "latitude", lineNum, fileName);
    rec.longitude = toDouble(tokens[3], "longitude", lineNum, fileName);
    rec.speed = toInt(tokens[4], "speed", lineNum, fileName);
    rec.course = toInt(tokens[5], "course", lineNum, fileName);
    rec.age = toInt(tokens[6], "age", lineNum, fileName);

    // Date and time are two separate tokens
    rec.dateTime = tokens[7] + " " + tokens[8];

    // ===================== Value checks ====================

    // 1. Speed must not exceed 40 knots (stored * 10 → max 400)
    if (rec.speed > 400) {
        char msg[512];
        sprintf(msg, "%s, line #%d: speed %d (= %d.%d knots) exceeds the maximum allowed (40)",
                fileName.c_str(), lineNum, rec.speed, rec.speed / 10, rec.speed % 10);
        throw ShipDataException(msg);
    }

    // 2. Course must be 0–359
    if (rec.course < 0 || rec.course > 359) {
        char msg[512];
        sprintf(msg, "%s, line #%d: course %d is out of range 0–359",
                fileName.c_str(), lineNum, rec.course);
        throw ShipDataException(msg);
    }

    // 3. Latitude must be -90…90
    if (rec.latitude < -90.0 || rec.latitude > 90.0) {
        char msg[512];
        sprintf(msg, "%s, line #%d: latitude %f is out of range -90…90",
                fileName.c_str(), lineNum, rec.latitude);
        throw ShipDataException(msg);
    }

    // 4. Longitude must be -180…180
    if (rec.longitude < -180.0 || rec.longitude > 180.0) {
        char msg[512];
        sprintf(msg, "%s, line #%d: longitude %f is out of range -180…180",
                fileName.c_str(), lineNum, rec.longitude);
        throw ShipDataException(msg);
    }

    // 5. Date/time format must be DD.MM.YYYY HH:MM
    if (!isValidDateTime(rec.dateTime)) {
        char msg[512];
        sprintf(msg, "%s, line #%d: invalid date/time format '%s' (expected DD.MM.YYYY HH:MM)",
                fileName.c_str(), lineNum, rec.dateTime.c_str());
        throw ShipDataException(msg);
    }

    return rec;
}

// ========================== processFile =====================================
/**
 * Opens a file, reads lines one by one, calls parseRecord for each.
 * Invalid lines are caught, counters incremented,
 * and messages printed via printf.
 */
void processFile(const string& filePath, ProcessingStatistics& stats) {
    ifstream ifs(filePath);
    if (!ifs.is_open()) {
        char msg[512];
        sprintf(msg, "Failed to open file: %s", filePath.c_str());
        throw ShipDataException(msg);
    }

    string line;
    int lineNum = 0;

    while (getline(ifs, line)) {
        lineNum++;

        // skip empty lines
        bool allSpace = true;
        for (int i = 0; i < (int)line.length(); i++) {
            int c = (int)line[i];
            if (c != ' ' && c != '\t' && c != '\r' && c != '\n') {
                allSpace = false;
                break;
            }
        }
        if (allSpace) continue;

        // try to parse the line
        try {
            ShipRecord rec = parseRecord(line, lineNum, filePath);

            // record is valid — increment counter
            stats.totalRecords++;

            // check for speed record
            if (rec.speed > stats.maxSpeedValue) {
                stats.maxSpeedValue = rec.speed;
                stats.maxSpeedShipId = rec.shipId;
            }

            // check for age record
            if (rec.age > stats.maxAgeValue) {
                stats.maxAgeValue = rec.age;
                stats.maxAgeRecord = rec;
            }

        }
        catch (exception& ex) {
            // validation error — record is invalid
            stats.invalidRecords++;
            stats.exceptionCount++;
            char msg[512];
            sprintf(msg, "** Exception #%d **\n%s",
                    stats.exceptionCount, ex.what());
            printf("%s\n\n", msg);
        }
    }

    ifs.close();   // close the file
}

// ========================== printStatistics =================================
/**
 * Prints the final processing statistics to the console.
 */
void printStatistics(const ProcessingStatistics& stats) {
    printf("=============================================\n");
    printf("           FINAL STATISTICS\n");
    printf("=============================================\n");
    printf("Total records processed        : %d\n", stats.totalRecords);
    printf("Invalid records                : %d\n", stats.invalidRecords);
    printf("Exceptions generated           : %d\n", stats.exceptionCount);
    printf("---------------------------------------------\n");
    printf("Ship with maximum speed:\n");
    printf("  Ship ID   : %d\n", stats.maxSpeedShipId);
    printf("  Speed     : %d.%d knots\n",
           stats.maxSpeedValue / 10, stats.maxSpeedValue % 10);
    printf("---------------------------------------------\n");
    printf("Record with maximum data age:\n");
    printf("  Record #  : %d\n", stats.maxAgeRecord.recordNumber);
    printf("  Ship ID   : %d\n", stats.maxAgeRecord.shipId);
    printf("  Latitude  : %f\n", stats.maxAgeRecord.latitude);
    printf("  Longitude : %f\n", stats.maxAgeRecord.longitude);
    printf("  Speed     : %d.%d knots\n",
           stats.maxAgeRecord.speed / 10, stats.maxAgeRecord.speed % 10);
    printf("  Course    : %d\n", stats.maxAgeRecord.course);
    printf("  Age       : %d min.\n", stats.maxAgeRecord.age);
    printf("  Time      : %s\n", stats.maxAgeRecord.dateTime.c_str());
    printf("=============================================\n");
}
