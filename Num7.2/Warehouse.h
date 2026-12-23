#ifndef WAREHOUSE_H
#define WAREHOUSE_H

// Task 7 part 2: warehouses, their command queues and the shared data.
#include <deque>
#include <mutex>
#include <string>
#include <vector>
#include <windows.h>

using namespace std;

// number of warehouses and the limit of one command queue.
// warehouses are numbered from 1, so the arrays are sized WAREHOUSES + 1
const int WAREHOUSES = 3;
const int QUEUE_LIMIT = 5;

// sleeps for the given time in ms
void sleepMs(int ms);

// waits a little, without holding the mutex
void waitForPlace();

// one command from the file
struct Command
{
    string type;    // push, pop or move
    int from;       // warehouse where the machine is taken or put
    int to;         // warehouse where the machine is moved (x in the file)
};

// one warehouse: number, capacity and the machines on it
struct Warehouse
{
    int id;
    int capacity;
    int machines;
};

// the work is stopped when the file is over
extern bool stopWork;

// the machines of the warehouses, protected by machineMutex
extern Warehouse warehouses[WAREHOUSES + 1];
extern mutex machineMutex;

// Queue of commands of one warehouse, protected by its own mutex.
// The queue has a limit, a command that does not fit is thrown away.
class WarehouseQueue
{
public:
    WarehouseQueue()
    {
        count = 0;
    }

    // puts one command, returns false if there is no free place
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

    // takes the first command; waits until a command comes or the work is closed
    Command get()
    {
        mutex.lock();
        while (count == 0 && !stopWork) {
            mutex.unlock();
            waitForPlace();
            mutex.lock();
        }
        if (count == 0) {
            // no commands and the work is closed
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

// queues of the warehouses
extern WarehouseQueue queues[WAREHOUSES + 1];

// puts a machine to the warehouse, waits for a free place;
// returns false if there is no place (the work is closed)
bool giveMachine(int id);

// takes a machine from the warehouse, waits while it is not empty;
// returns false if the warehouse is empty (the work is closed)
bool takeMachine(int id);

// prints the number of machines on every warehouse
void printStock();

#endif
