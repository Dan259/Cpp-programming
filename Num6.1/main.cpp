// Task 6 part 1
// Reads ship trajectory data from files, puts it into a list
// and finds which ships were only in the Japan Sea,
// only in the Pacific Ocean, and which crossed between them.

#include <iostream>
#include <set>
#include "ShipData.h"

using namespace std;

int main()
{
    ShipData data;
    data.readConfig("config.txt");

    list<ShipRecord> records;
    data.loadAll(records);

    cout << endl;
    cout << "Total records: " << records.size() << endl;
    cout << endl;

    set<int> japanOnly;
    set<int> pacificOnly;
    set<int> crossing;

    data.classifyShips(records, japanOnly, pacificOnly, crossing);

    cout << "Japan Sea only (" << japanOnly.size() << "): ";
    set<int>::iterator it;
    for (it = japanOnly.begin(); it != japanOnly.end(); it++)
    {
        cout << *it << " ";
    }
    cout << endl;

    cout << "Pacific Ocean only (" << pacificOnly.size() << "): ";
    for (it = pacificOnly.begin(); it != pacificOnly.end(); it++)
    {
        cout << *it << " ";
    }
    cout << endl;

    cout << "Crossed between the seas (" << crossing.size() << "): ";
    for (it = crossing.begin(); it != crossing.end(); it++)
    {
        cout << *it << " ";
    }
    cout << endl;

    return 0;
}
