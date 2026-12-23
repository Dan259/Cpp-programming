#include "Warehouse.h"
#include <iostream>

using namespace std;

// the machines of the warehouses, index 0 is not used
Warehouse warehouses[WAREHOUSES + 1];
mutex machineMutex;

// queues of the warehouses
WarehouseQueue queues[WAREHOUSES + 1];

// the work is stopped when the file is over
bool stopWork = false;

// sleeps for the given time in ms
void sleepMs(int ms)
{
    Sleep(ms);
}

// waits a little, without holding the mutex
void waitForPlace()
{
    Sleep(100);
}

// puts a machine to the warehouse, waits for a free place.
// While the warehouse is full this function waits, so the move on the
// first warehouse does not finish until the take on the second one ends.
bool giveMachine(int id)
{
    machineMutex.lock();
    while (warehouses[id].machines >= warehouses[id].capacity && !stopWork) {
        machineMutex.unlock();
        waitForPlace();
        machineMutex.lock();
    }
    if (warehouses[id].machines >= warehouses[id].capacity) {
        // the work is closed and there is still no free place
        machineMutex.unlock();
        return false;
    }
    warehouses[id].machines++;
    machineMutex.unlock();
    return true;
}

// takes a machine from the warehouse, waits while it is not empty.
// Returns false if the warehouse is still empty (the work is closed).
bool takeMachine(int id)
{
    machineMutex.lock();
    while (warehouses[id].machines == 0 && !stopWork) {
        machineMutex.unlock();
        waitForPlace();
        machineMutex.lock();
    }
    if (warehouses[id].machines == 0) {
        machineMutex.unlock();
        return false;
    }
    warehouses[id].machines--;
    machineMutex.unlock();
    return true;
}

// prints the number of machines on every warehouse
void printStock()
{
    machineMutex.lock();
    cout << "Machines:";
    for (int i = 1; i <= WAREHOUSES; i++)
        cout << "  " << warehouses[i].machines;
    cout << endl;
    machineMutex.unlock();
}
