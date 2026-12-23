#include <iostream>
#include <fstream>
#include <vector>
#include <set>
#include <queue>
#include <ctime>
#include <cstdio>
#include "ItemData.h"

using namespace std;

const int COUNT = 10000;
const int RUNS = 5;

const int ADD_PART = 10;
const int DEL_PART = 5;

ItemData makeItem(int n)
{
    ItemData item;
    item.id = 1000 + n;
    item.lat = (float)(3000 + n % 500) / 100.0;
    item.lon = (float)(10000 + n % 700) / 100.0;
    item.speed = 5 + n % 100;
    item.course = n % 360;
    item.time = 20160701000000LL + n;
    sprintf(item.port, "PORT-%d", n % 20);
    return item;
}

void playWithSet(const vector<ItemData>& items)
{
    set<ItemData> s;
    int i = 0;
    while (i < (int)items.size() || !s.empty()) {
        for (int k = 0; k < ADD_PART && i < (int)items.size(); k++) {
            s.insert(items[i]);
            i++;
        }
        for (int k = 0; k < DEL_PART && !s.empty(); k++) {
            s.erase(s.begin());
        }
    }
}

void playWithQueue(const vector<ItemData>& items)
{
    priority_queue<ItemData> q;
    int i = 0;
    while (i < (int)items.size() || !q.empty()) {
        for (int k = 0; k < ADD_PART && i < (int)items.size(); k++) {
            q.push(items[i]);
            i++;
        }
        for (int k = 0; k < DEL_PART && !q.empty(); k++) {
            q.pop();
        }
    }
}

int main()
{
    vector<ItemData> items;
    for (int n = 0; n < COUNT; n++) {
        items.push_back(makeItem(n));
    }

    ofstream out("Task6_Part5_result.txt");

    cout << "Size of one record: " << sizeof(ItemData) << " bytes" << endl;
    cout << "Number of records: " << COUNT << endl;
    cout << "Number of measurements: " << RUNS << endl << endl;

    out << "Size of one record: " << sizeof(ItemData) << " bytes" << endl;
    out << "Number of records: " << COUNT << endl;
    out << "Number of measurements: " << RUNS << endl << endl;

    double sumSet = 0, sumQueue = 0;

    for (int r = 1; r <= RUNS; r++) {
        clock_t start = clock();
        playWithSet(items);
        double tSet = (double)(clock() - start) * 1000.0 / CLOCKS_PER_SEC;

        start = clock();
        playWithQueue(items);
        double tQueue = (double)(clock() - start) * 1000.0 / CLOCKS_PER_SEC;

        sumSet += tSet;
        sumQueue += tQueue;

        cout << "Measurement " << r << ":  set = " << tSet
             << " ms,  priority_queue = " << tQueue << " ms" << endl;
        out << "Measurement " << r << ":  set = " << tSet
            << " ms,  priority_queue = " << tQueue << " ms" << endl;
    }

    double avgSet = sumSet / RUNS;
    double avgQueue = sumQueue / RUNS;

    cout << endl << "Average time of std::set: " << avgSet << " ms" << endl;
    cout << "Average time of priority_queue: " << avgQueue << " ms" << endl;
    if (avgQueue < avgSet)
        cout << "The priority queue is faster, the set is " << avgSet / avgQueue
             << " times slower" << endl;
    else
        cout << "The set is faster, the priority queue is " << avgQueue / avgSet
             << " times slower" << endl;

    out << endl << "Average time of std::set: " << avgSet << " ms" << endl;
    out << "Average time of priority_queue: " << avgQueue << " ms" << endl;
    if (avgQueue < avgSet)
        out << "The priority queue is faster, the set is " << avgSet / avgQueue
            << " times slower" << endl;
    else
        out << "The set is faster, the priority queue is " << avgQueue / avgSet
            << " times slower" << endl;

    out.close();

    return 0;
}
