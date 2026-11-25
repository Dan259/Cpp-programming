#ifndef DRON_DATA_CONTAINER_H
#define DRON_DATA_CONTAINER_H

#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>

const int MAX_DATA = 100;

template <class T>
class DronDataContainer {
public:
    T data[MAX_DATA];
    int dataCounter;

    DronDataContainer() {
        dataCounter = 0;
    }

    void addData(T item) {
        if (dataCounter < MAX_DATA) {
            data[dataCounter] = item;
            dataCounter++;
        } else {
            std::cout << "Container is full!" << std::endl;
        }
    }

    void cleanContainer() {
        dataCounter = 0;
    }

    void sortData() {
        // Using simple bubble sort to keep it student-like
        for (int i = 0; i < dataCounter - 1; ++i) {
            for (int j = 0; j < dataCounter - i - 1; ++j) {
                if (data[j + 1] < data[j]) {
                    T temp = data[j];
                    data[j] = data[j + 1];
                    data[j + 1] = temp;
                }
            }
        }
    }

    T maxData() {
        T max_val = data[0];
        for (int i = 1; i < dataCounter; ++i) {
            if (data[i] > max_val) {
                max_val = data[i];
            }
        }
        return max_val;
    }

    T minData() {
        T min_val = data[0];
        for (int i = 1; i < dataCounter; ++i) {
            if (data[i] < min_val) {
                min_val = data[i];
            }
        }
        return min_val;
    }

    void info() {
        std::cout << "Container info (elements: " << dataCounter << "):" << std::endl;
        for (int i = 0; i < dataCounter; ++i) {
            std::cout << data[i] << std::endl;
        }
    }

    void saveToFile(std::string filename) {
        std::ofstream file(filename);
        if (file.is_open()) {
            for (int i = 0; i < dataCounter; ++i) {
                file << data[i] << std::endl;
            }
            file.close();
            std::cout << "Data saved to " << filename << std::endl;
        } else {
            std::cout << "Error: Could not open file for writing!" << std::endl;
        }
    }
};

#endif
