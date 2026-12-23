#include "Warehouse.h"
#include <iostream>

using namespace std;

Warehouse warehouses[WAREHOUSES + 1];
mutex machineMutex;

WarehouseQueue queues[WAREHOUSES + 1];

bool stopWork = false;

void sleepMs(int ms)
{
    Sleep(ms);
}

void waitForPlace()
{
    Sleep(100);
}

bool giveMachine(int id)
{
    machineMutex.lock();
    while (warehouses[id].machines >= warehouses[id].capacity && !stopWork) {
        machineMutex.unlock();
        waitForPlace();
        machineMutex.lock();
    }
    if (warehouses[id].machines >= warehouses[id].capacity) {
        machineMutex.unlock();
        return false;
    }
    warehouses[id].machines++;
    machineMutex.unlock();
    return true;
}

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

void printStock()
{
    machineMutex.lock();
    cout << "Machines:";
    for (int i = 1; i <= WAREHOUSES; i++)
        cout << "  " << warehouses[i].machines;
    cout << endl;
    machineMutex.unlock();
}
