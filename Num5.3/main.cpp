#include "ShipsData.h"
#include <iostream>
#include <cstdio>

using namespace std;

const string CONFIG_FILE = "config.txt";

int main() {
    printf("========================================================\n");
    printf("  Reading and processing ship trajectory data\n");
    printf("========================================================\n\n");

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

    printStatistics(stats);


    return 0;
}
