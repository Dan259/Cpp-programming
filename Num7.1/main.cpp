#include <iostream>
#include <fstream>
#include <vector>
#include <thread>
#include <functional>
#include <chrono>
#include "ShipData.h"
#include "Cluster.h"

using namespace std;

const int COUNTS[4] = {1, 5, 10, 20};

double runClustering(const vector<ShipData>& points, int threadCount, PartResult& best)
{
    int n = (int)points.size();
    int part = n / threadCount;

    vector<PartResult> results(threadCount);
    vector<thread> threads;

    chrono::steady_clock::time_point start = chrono::steady_clock::now();

    for (int t = 0; t < threadCount; t++) {
        int from = t * part;
        int to = (t == threadCount - 1) ? n : from + part;
        threads.push_back(thread(countPart, cref(points), from, to, ref(results[t])));
    }
    for (int t = 0; t < threadCount; t++) {
        threads[t].join();
    }

    chrono::steady_clock::time_point stop = chrono::steady_clock::now();
    double time = chrono::duration<double, milli>(stop - start).count();

    best.potential = 0.0;
    best.number = -1;
    for (int t = 0; t < threadCount; t++) {
        if (results[t].number != -1 && results[t].potential > best.potential) {
            best.potential = results[t].potential;
            best.number = results[t].number;
        }
    }

    return time;
}

int main()
{
    ifstream fin("data/Task7_Part1_data.txt");
    vector<ShipData> points;
    ShipData s;
    while (fin >> s.id >> s.lat >> s.lon >> s.speed >> s.course) {
        points.push_back(s);
    }
    fin.close();

    ofstream out("Task7_Part1_result.txt");

    cout << "Ships in the file: " << points.size() << endl;
    cout << "a = 1, b = 0.001 1/m" << endl << endl;
    out << "Ships in the file: " << points.size() << endl;
    out << "a = 1, b = 0.001 1/m" << endl << endl;

    PartResult best;
    for (int k = 0; k < 4; k++) {
        int threadCount = COUNTS[k];
        double time = runClustering(points, threadCount, best);

        cout << "Threads: " << threadCount << "   time: " << time << " ms"
             << "   ship with the biggest potential: id " << points[best.number].id << endl;
        out << "Threads: " << threadCount << "   time: " << time << " ms"
            << "   ship with the biggest potential: id " << points[best.number].id << endl;
    }

    ShipData bestShip = points[best.number];
    cout << endl;
    cout << "The point with the biggest potential (center of the cluster):" << endl;
    cout << "id = " << bestShip.id << "   lat = " << bestShip.lat << "   lon = " << bestShip.lon << endl;
    cout << "Potential = " << best.potential << endl;
    cout << "Coordinates on the map: " << bestShip.lat << ", " << bestShip.lon << endl;

    out << endl;
    out << "The point with the biggest potential (center of the cluster):" << endl;
    out << "id = " << bestShip.id << "   lat = " << bestShip.lat << "   lon = " << bestShip.lon << endl;
    out << "Potential = " << best.potential << endl;
    out << "Coordinates on the map: " << bestShip.lat << ", " << bestShip.lon << endl;s

    out.close();

    return 0;
}
