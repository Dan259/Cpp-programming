// Task 6 part 3: every pair of ships that is closer than 50 km is
// put into a std::priority_queue, then the pairs are taken from the
// queue (closest first) and written to a result file.
#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include "ShipData.h"
#include "PairShipData.h"

using namespace std;

// ships closer than this distance (in km) are dangerous
const double LIMIT = 50.0;

int main()
{
    // read all ships from the data file
    ifstream fin("data/Task6_Part3_data.txt");
    vector<ShipData> ships;
    ShipData s;
    while (fin >> s.id >> s.lat >> s.lon >> s.speed >> s.course) {
        ships.push_back(s);
    }
    fin.close();

    // build all pairs and keep only the close ones
    priority_queue<PairShipData> pairs;
    for (int i = 0; i < (int)ships.size(); i++) {
        for (int j = i + 1; j < (int)ships.size(); j++) {
            PairShipData p;
            p.lonFirst = ships[i].lon;
            p.latFirst = ships[i].lat;
            p.speedFirst = ships[i].speed;
            p.courseFirst = ships[i].course;
            p.lonSecond = ships[j].lon;
            p.latSecond = ships[j].lat;
            p.speedSecond = ships[j].speed;
            p.courseSecond = ships[j].course;

            if (p.getDistance() < LIMIT) {
                pairs.push(p);
            }
        }
    }

    // take the pairs from the queue and print them to the screen and to the file
    ofstream out("Task6_Part3_result.txt");
    int n = 1;
    while (!pairs.empty()) {
        PairShipData p = pairs.top();
        pairs.pop();

        cout << n << ") " << p.latFirst << "  " << p.lonFirst << "  " << p.speedFirst << "  " << p.courseFirst
             << "   |   " << p.latSecond << "  " << p.lonSecond << "  " << p.speedSecond << "  " << p.courseSecond
             << "   |   " << p.getDistance() << " km" << endl;
        out << n << ") " << p.latFirst << "  " << p.lonFirst << "  " << p.speedFirst << "  " << p.courseFirst
            << "   |   " << p.latSecond << "  " << p.lonSecond << "  " << p.speedSecond << "  " << p.courseSecond
            << "   |   " << p.getDistance() << " km" << endl;
        n++;
    }
    out.close();

    return 0;
}
