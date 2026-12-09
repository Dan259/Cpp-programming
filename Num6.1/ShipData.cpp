#include "ShipData.h"
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

// longitude that separates the Japan Sea from the Pacific Ocean
const double BORDER = 140.96385;

void ShipData::readConfig(string configPath)
{
    ifstream config(configPath);
    string line;

    while (getline(config, line))
    {
        if (line != "")
        {
            fileNames.push_back(line);
        }
    }
}

void ShipData::loadAll(list<ShipRecord>& records)
{
    for (int i = 0; i < fileNames.size(); i++)
    {
        ifstream file(fileNames[i]);
        cout << "Reading file: " << fileNames[i] << endl;

        string line;
        while (getline(file, line))
        {
            ShipRecord rec;
            istringstream iss(line);

            iss >> rec.recordNumber >> rec.shipId >> rec.latitude
                >> rec.longitude >> rec.speed >> rec.course
                >> rec.dataAge >> rec.date >> rec.time;

            records.push_back(rec);
        }
    }
}

void ShipData::classifyShips(list<ShipRecord>& records, set<int>& japanOnly,
                             set<int>& pacificOnly, set<int>& crossing)
{
    // ships that were in each sea (set has no duplicates)
    set<int> seenInJapan;
    set<int> seenInPacific;

    list<ShipRecord>::iterator it;
    for (it = records.begin(); it != records.end(); it++)
    {
        if (it->longitude < BORDER)
        {
            seenInJapan.insert(it->shipId);
        }
        else
        {
            seenInPacific.insert(it->shipId);
        }
    }

    // if a ship is in both sets, it crossed between the seas
    for (it = seenInJapan.begin(); it != seenInJapan.end(); it++)
    {
        if (seenInPacific.count(*it) > 0)
        {
            crossing.insert(*it);
        }
        else
        {
            japanOnly.insert(*it);
        }
    }

    for (it = seenInPacific.begin(); it != seenInPacific.end(); it++)
    {
        if (seenInJapan.count(*it) == 0)
        {
            pacificOnly.insert(*it);
        }
    }
}
