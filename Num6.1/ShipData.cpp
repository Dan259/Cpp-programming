#include "ShipData.h"
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

const double BORDER = 140.96385;

void ShipData::readConfig(string configPath)
{
    ifstream config(configPath);
    string line;

    while (getline(config, line))
    {
        if (!line.empty())
        {
            fileNames.push_back(line);
        }
    }
}

void ShipData::loadAll(list<ShipRecord>& records)
{
    for (const string& fileName : fileNames)
    {
        ifstream file(fileName);
        cout << "Reading file: " << fileName << endl;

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
	
    set<int> seenInJapan;
    set<int> seenInPacific;

    for (const ShipRecord& rec : records)
    {
        if (rec.longitude < BORDER)
        {
            seenInJapan.insert(rec.shipId);
        }
        else
        {
            seenInPacific.insert(rec.shipId);
        }
    }

    for (int id : seenInJapan)
    {
        if (seenInPacific.count(id) > 0)
        {
            crossing.insert(id);
        }
        else
        {
            japanOnly.insert(id);
        }
    }

    for (int id : seenInPacific)
    {
        if (seenInJapan.count(id) == 0)
        {
            pacificOnly.insert(id);
        }
    }
}
