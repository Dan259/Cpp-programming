#include <iostream>
#include <vector>
#include "dron_data_container.h"
#include "dron_data_types.h"

int main() {
    std::cout << "--- Scenario 1: Temperature ---" << std::endl;
    DronDataContainer<int> tempContainer;
    tempContainer.addData(20);
    tempContainer.addData(25);
    tempContainer.addData(18);
    tempContainer.addData(22);
    tempContainer.addData(21);

    std::cout << "Min: " << tempContainer.minData() << std::endl;
    std::cout << "Max: " << tempContainer.maxData() << std::endl;
    std::cout << "Avg: " << (double)tempContainer.minData() + (double)tempContainer.maxData() / 2 << std::endl;
    
    std::cout << "\n--- Scenario 2: Depth ---" << std::endl;
    DronDataContainer<double> depthContainer;
    depthContainer.addData(10.5);
    depthContainer.addData(25.2);
    depthContainer.addData(5.1);
    depthContainer.addData(40.8);
    depthContainer.addData(15.0);

    std::cout << "Min: " << depthContainer.minData() << std::endl;
    std::cout << "Max: " << depthContainer.maxData() << std::endl;

    std::cout << "\n--- Scenario 3: DronData ---" << std::endl;
    DronDataContainer<DronData> complexContainer;
    complexContainer.addData(DronData(Time(12, 0, 0), 15.5, 10.0));
    complexContainer.addData(DronData(Time(12, 1, 0), 14.0, 12.5));
    complexContainer.addData(DronData(Time(11, 59, 0), 16.0, 8.0));
    complexContainer.addData(DronData(Time(12, 2, 0), 13.0, 15.0));
    complexContainer.addData(DronData(Time(12, 0, 30), 14.5, 11.0));

    std::cout << "Original data:" << std::endl;
    complexContainer.info();

    complexContainer.sortData();
    std::cout << "\nSorted data (by Time):" << std::endl;
    complexContainer.info();

    std::cout << "\nMin record: " << complexContainer.minData() << std::endl;
    std::cout << "Max record: " << complexContainer.maxData() << std::endl;

    complexContainer.saveToFile("dron_logs.txt");

    return 0;
}
