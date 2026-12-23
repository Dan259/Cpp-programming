// Task 7 part 2: three warehouses worked by several threads.
// One thread reads the commands from the file and puts them into the
// queue of every warehouse, every warehouse has its own thread.
#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <thread>
#include "Warehouse.h"

using namespace std;

// time of one operation in ms. A move is made as a take and a take-on,
// so it takes TIME_TAKE + TIME_TAKE_ON = 5 s
const int TIME_TAKE_ON = 3000;
const int TIME_TAKE = 2000;
// interval between the commands of the reader thread
const int INTERVAL = 2000;
// capacity of every warehouse
const int CAPACITY = 20;

// list of the commands thrown away from the full queues
vector<Command> dropped;
mutex droppedMutex;

// work of the thread of one warehouse
void warehouseThread(int id)
{
    while (true) {
        Command c = queues[id].get();
        if (c.type == "") {
            // no commands in the queue and the work is closed
            break;
        }

        if (c.type == "push") {
            // the machine is put to the warehouse, waiting for a free place
            if (giveMachine(id)) {
                cout << "Warehouse " << id << ": push, machines "
                     << warehouses[id].machines << endl;
                sleepMs(TIME_TAKE_ON);
            } else {
                cout << "Warehouse " << id << ": push is not made, no free place" << endl;
            }
        }

        if (c.type == "pop") {
            // the machine is taken from the warehouse
            if (takeMachine(id)) {
                cout << "Warehouse " << id << ": pop, machines "
                     << warehouses[id].machines << endl;
                sleepMs(TIME_TAKE);
            } else {
                cout << "Warehouse " << id << ": pop is not made, the warehouse is empty" << endl;
            }
        }

        if (c.type == "move") {
            // a move is a pop from this warehouse and a push to the other
            // one. The push waits for a free place on the second warehouse,
            // so the move on the first warehouse does not finish until the
            // take on the second one ends.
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
                // there is no free place, the machine is back
                machineMutex.lock();
                warehouses[id].machines++;
                machineMutex.unlock();
                cout << "Warehouse " << to << ": no free place, the machine is back" << endl;
            }
        }

        // the number of machines after the command is shown on the console
        printStock();
    }
}

// work of the reader thread: it reads the commands and puts them into
// the queue of the warehouse that is named in the second column
void readerThread()
{
    ifstream fin("commands.txt");
    string line;
    while (getline(fin, line)) {
        if (line == "")
            continue;

        // the third column is x for push and pop, and a number for move
        istringstream sin(line);
        string type, third;
        int from;
        sin >> type >> from >> third;

        Command c;
        c.type = type;
        c.from = from;
        if (type == "move") {
            // stoi converts the third column to a number
            c.to = stoi(third);
        } else {
            c.to = 0;
        }

        int id = c.from;
        if (!queues[id].add(c)) {
            // the queue is full, the command is thrown away and saved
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

    // the file is over, the warehouse threads finish their work
    stopWork = true;
}

int main()
{
    // the warehouses are empty at the beginning
    for (int i = 1; i <= WAREHOUSES; i++) {
        warehouses[i].id = i;
        warehouses[i].capacity = CAPACITY;
        warehouses[i].machines = 0;
    }

    // one thread for every warehouse and the reader thread
    vector<thread> workers;
    for (int i = 1; i <= WAREHOUSES; i++)
        workers.push_back(thread(warehouseThread, i));

    thread reader(readerThread);

    // the primary thread waits for the end of all the other threads
    reader.join();
    for (int i = 0; i < WAREHOUSES; i++)
        workers[i].join();

    cout << endl << "The work is over." << endl;
    cout << "Machines on the warehouses:" << endl;
    for (int i = 1; i <= WAREHOUSES; i++)
        cout << "  warehouse " << warehouses[i].id << ": "
             << warehouses[i].machines << " machines" << endl;

    // the commands that were thrown away are shown at the end
    cout << endl << "Thrown away commands: " << dropped.size() << endl;
    droppedMutex.lock();
    for (int i = 0; i < (int)dropped.size(); i++)
        cout << "  " << dropped[i].type << " " << dropped[i].from << " " << dropped[i].to << endl;
    droppedMutex.unlock();

    return 0;
}
