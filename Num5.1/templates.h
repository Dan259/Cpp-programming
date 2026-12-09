#ifndef TEMPLATES_H
#define TEMPLATES_H

#include <string>
#include <vector>

template <typename T>
T minValue(const T arr[], int size) {
    T min_val = arr[0];
    for (int i = 1; i < size; ++i) {
        if (arr[i] < min_val) {
            min_val = arr[i];
        }
    }
    return min_val;
}

template <typename T>
T maxValue(const T arr[], int size) {
    T max_val = arr[0];
    for (int i = 1; i < size; ++i) {
        if (arr[i] > max_val) {
            max_val = arr[i];
        }
    }
    return max_val;
}

template <typename T>
double avgValue(const T arr[], int size) {
    double sum = 0;
    for (int i = 0; i < size; ++i) {
        sum += arr[i];
    }
    return sum / size;
}

template <typename T>
double valueRange(const T arr[], int size) {
    if (size == 0) return 0;
    return (double)maxValue(arr, size) - (double)minValue(arr, size);
}

template <typename T>
bool isInRange(T value, T min_v, T max_v) {
    return value >= min_v && value <= max_v;
}

template <typename T>
int countInRange(const T arr[], int size, T min_v, T max_v) {
    int count = 0;
    for (int i = 0; i < size; ++i) {
        if (isInRange(arr[i], min_v, max_v)) {
            count++;
        }
    }
    return count;
}

#endif
