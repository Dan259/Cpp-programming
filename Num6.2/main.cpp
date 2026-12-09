#include <iostream>
#include <fstream>
#include <map>
#include <set>
#include <string>
#include <vector>
#include <cstdio>
#include "ShipData.h"

using namespace std;

int main()
{
    // read the file names from the config file
    ifstream config("config.txt");
    vector<string> files;
    string name;
    while (getline(config, name)) {
        if (name[0] == '#')
            continue;
        files.push_back(name);
    }
    config.close();

    // map: key is the ship ID, value is the set of its points
    map<int, set<ShipData>> ships;

    for (int i = 0; i < (int)files.size(); i++) {
        ifstream fin(files[i].c_str());
        char line[256];
        while (fin.getline(line, 256)) {
            int num, id, speed, course, age;
            float lat, lon;
            char date[20], tim[20];
            sscanf(line, "%d %d %f %f %d %d %d %s %s",
                   &num, &id, &lat, &lon, &speed, &course, &age, date, tim);

            int dd, mm, yy, hh, mi;
            sscanf(date, "%d.%d.%d", &dd, &mm, &yy);
            sscanf(tim, "%d:%d", &hh, &mi);

            ShipData sd;
            sd.lat = lat;
            sd.lon = lon;
            sd.speed = speed;
            sd.course = course;
            sd.time = (long long)yy * 100000000 + mm * 1000000 + dd * 10000 + hh * 100 + mi;
            sprintf(sd.dateTime, "%s %s", date, tim);

            // insert() ignores a point if this ship already has
            // a point from the same moment of time
            ships[id].insert(sd);
        }
        fin.close();
    }

    // write the result to a file and print it to the console
    ofstream out("Task6_Part2_result.txt");
    for (map<int, set<ShipData>>::iterator it = ships.begin(); it != ships.end(); it++) {
        cout << "Ship " << it->first << endl;
        out << "Ship " << it->first << endl;
        for (set<ShipData>::iterator p = it->second.begin(); p != it->second.end(); p++) {
            cout << p->lat << "  " << p->lon << "  " << p->speed << "  "
                 << p->course << "  " << p->dateTime << endl;
            out << p->lat << "  " << p->lon << "  " << p->speed << "  "
                << p->course << "  " << p->dateTime << endl;
        }
        cout << endl;
        out << endl;
    }
    out.close();

    return 0;
}
