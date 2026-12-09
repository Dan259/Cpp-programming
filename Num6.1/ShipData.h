// Reading ship data from files and counting ships by sea

#pragma once

#include <string>
#include <vector>
#include <list>
#include <set>
#include "ShipRecord.h"

using namespace std;

class ShipData
{
public:
    // reads file names from the config file
    void readConfig(string configPath);

    // reads all data files into a list
    void loadAll(list<ShipRecord>& records);

    // splits ships into those that were only in the Japan Sea,
    // only in the Pacific Ocean and those that crossed between them
    void classifyShips(list<ShipRecord>& records, set<int>& japanOnly,
                       set<int>& pacificOnly, set<int>& crossing);

private:
    vector<string> fileNames;
};
