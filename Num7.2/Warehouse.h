#ifndef WAREHOUSE_H
#define WAREHOUSE_H

#include <deque>
#include <mutex>
#include <string>
#include <vector>
#include <windows.h>

using namespace std;

const int WAREHOUSES = 3;
const int QUEUE_LIMIT = 5;

void sleepMs(int ms);

void waitForPlace();

struct Command
{
    string type; 
    int from;
    int to;
};

struct Warehouse
{
    int id;
    int capacity;
    int machines;
};

extern bool stopWork;

extern Warehouse warehouses[WAREHOUSES + 1];
extern mutex machineMutex;

class WarehouseQueue
{
public:
    WarehouseQueue()
    {
        count = 0;
    }

    bool add(Command c)
    {
        mutex.lock();
        if (count >= QUEUE_LIMIT) {
            mutex.unlock();
            return false;
        }
        items.push_back(c);
        count++;
        mutex.unlock();
        return true;
    }

    Command get()
    {
        mutex.lock();
        while (count == 0 && !stopWork) {
            mutex.unlock();
            waitForPlace();
            mutex.lock();
        }
        if (count == 0) {
            mutex.unlock();
            Command empty;
            return empty;
        }
        Command c = items.front();
        items.pop_front();
        count--;
        mutex.unlock();
        return c;
    }

private:
    deque<Command> items;
    int count;
    mutex mutex;
};

extern WarehouseQueue queues[WAREHOUSES + 1];

bool giveMachine(int id);

bool takeMachine(int id);

void printStock();

#endif
