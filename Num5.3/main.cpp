// ============================================================================
//  Task 5 Part 3 — Exception Handling
//  main.cpp — entry point
//  Author: student learning C++
// ============================================================================

#include "ShipsData.h"
#include <iostream>
#include <cstdio>

using namespace std;

// Path to the configuration file
const string CONFIG_FILE = "config.txt";

int main() {
    // Line-buffered output (otherwise printf may not flush text)
    setvbuf(stdout, NULL, _IOLBF, 0);
    setvbuf(stderr, NULL, _IOLBF, 0);

    printf("========================================================\n");
    printf("  Reading and processing ship trajectory data\n");
    printf("========================================================\n\n");

    // ---- 1. Read configuration ----
    printf("Loading file list from: %s\n", CONFIG_FILE.c_str());

    vector<string> filepaths;

    try {
        filepaths = readConfigFile(CONFIG_FILE);
    }
    catch (exception& ex) {
        printf("** Fatal error: %s\n", ex.what());
        return 1;
    }

    printf("Files found: %d\n\n", (int)filepaths.size());

    // ---- 2. Process each file ----
    ProcessingStatistics stats;

    for (int i = 0; i < (int)filepaths.size(); i++) {
        printf("--- Processing file: %s ---\n", filepaths[i].c_str());

        try {
            processFile(filepaths[i], stats);
        }
        catch (exception& ex) {
            stats.exceptionCount++;
            stats.invalidRecords++;
            char msg[512];
            sprintf(msg, "** Exception #%d **\n%s",
                    stats.exceptionCount, ex.what());
            printf("%s\n\n", msg);
        }
    }

    printf("\n");

    // ---- 3. Print results ----
    printStatistics(stats);

    // Wait for key press
    printf("\nPress Enter to exit...");
    cin.get();

    return 0;
}
