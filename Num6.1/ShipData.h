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
    void readConfig(string configPath);

    void loadAll(list<ShipRecord>& records);

    void classifyShips(list<ShipRecord>& records, set<int>& japanOnly,
                       set<int>& pacificOnly, set<int>& crossing);

private:
    vector<string> fileNames;
};
