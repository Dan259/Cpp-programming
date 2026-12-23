#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <thread>
#include "Warehouse.h"

using namespace std;

const int TIME_TAKE_ON = 3000;
const int TIME_TAKE = 2000;
const int INTERVAL = 2000;
const int CAPACITY = 20;

vector<Command> dropped;
mutex droppedMutex;

void warehouseThread(int id)
{
    while (true) {
        Command c = queues[id].get();
        if (c.type == "") {
            break;
        }

        if (c.type == "push") {
            if (giveMachine(id)) {
                cout << "Warehouse " << id << ": push, machines "
                     << warehouses[id].machines << endl;
                sleepMs(TIME_TAKE_ON);
            } else {
                cout << "Warehouse " << id << ": push is not made, no free place" << endl;
            }
        }

        if (c.type == "pop") {
            if (takeMachine(id)) {
                cout << "Warehouse " << id << ": pop, machines "
                     << warehouses[id].machines << endl;
                sleepMs(TIME_TAKE);
            } else {
                cout << "Warehouse " << id << ": pop is not made, the warehouse is empty" << endl;
            }
        }

        if (c.type == "move") {
            int to = c.to;

            if (!takeMachine(id)) {
                cout << "Warehouse " << id << ": move is not made, the warehouse is empty" << endl;
                printStock();
                continue;
            }
            cout << "Warehouse " << id << ": move, machines "
                 << warehouses[id].machines << endl;
            sleepMs(TIME_TAKE);

            if (giveMachine(to)) {
                cout << "Warehouse " << to << ": move accepted, machines "
                     << warehouses[to].machines << endl;
                sleepMs(TIME_TAKE_ON);
            } else {
                machineMutex.lock();
                warehouses[id].machines++;
                machineMutex.unlock();
                cout << "Warehouse " << to << ": no free place, the machine is back" << endl;
            }
        }

        printStock();
    }
}

void readerThread()
{
    ifstream fin("commands.txt");
    string line;
    while (getline(fin, line)) {
        if (line == "")
            continue;

        istringstream sin(line);
        string type, third;
        int from;
        sin >> type >> from >> third;

        Command c;
        c.type = type;
        c.from = from;
        if (type == "move") {
            c.to = stoi(third);
        } else {
            c.to = 0;
        }

        int id = c.from;
        if (!queues[id].add(c)) {
            droppedMutex.lock();
            dropped.push_back(c);
            droppedMutex.unlock();
            cout << "Command " << type << " " << from << " " << third
                 << " is thrown away (queue is full)" << endl;
        } else {
            cout << "Command " << type << " " << from << " " << third
                 << " is put into the queue of warehouse " << id << endl;
        }
        sleepMs(INTERVAL);
    }
    fin.close();

    stopWork = true;
}

int main()
{
    for (int i = 1; i <= WAREHOUSES; i++) {
        warehouses[i].id = i;
        warehouses[i].capacity = CAPACITY;
        warehouses[i].machines = 0;
    }

    vector<thread> workers;
    for (int i = 1; i <= WAREHOUSES; i++)
        workers.push_back(thread(warehouseThread, i));

    thread reader(readerThread);

    reader.join();
    for (int i = 0; i < WAREHOUSES; i++)
        workers[i].join();

    cout << endl << "The work is over." << endl;
    cout << "Machines on the warehouses:" << endl;
    for (int i = 1; i <= WAREHOUSES; i++)
        cout << "  warehouse " << warehouses[i].id << ": "
             << warehouses[i].machines << " machines" << endl;

    cout << endl << "Thrown away commands: " << dropped.size() << endl;
    droppedMutex.lock();
    for (int i = 0; i < (int)dropped.size(); i++)
        cout << "  " << dropped[i].type << " " << dropped[i].from << " " << dropped[i].to << endl;
    droppedMutex.unlock();

    return 0;
}
