#ifndef TEMPLATES_H
#define TEMPLATES_H

#include <string>
#include <vector>

// Minimum value in a series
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

// Maximum value in a series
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

// Average value in a series
// We return double because average is often not an integer
template <typename T>
double avgValue(const T arr[], int size) {
    double sum = 0;
    for (int i = 0; i < size; ++i) {
        sum += arr[i];
    }
    return sum / size;
}

// Range of values (Max - Min)
// This might need specialized handling for BirthDate, 
// but let's assume it's for numerical types for now.
// For BirthDate, "range" is a bit ambiguous, maybe it's the age range.
// But let's stick to numerical for the generic template.
template <typename T>
double valueRange(const T arr[], int size) {
    if (size == 0) return 0;
    return (double)maxValue(arr, size) - (double)minValue(arr, size);
}

// Check if value is in range [min, max]
template <typename T>
bool isInRange(T value, T min_v, T max_v) {
    return value >= min_v && value <= max_v;
}

// Count how many values are in range [min, max]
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
