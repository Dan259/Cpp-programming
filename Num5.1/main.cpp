#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include "student.h"
#include "templates.h"

// Simple function to parse date string "DD.MM.YYYY" into BirthDate object
BirthDate parseDate(std::string dateStr) {
    int d, m, y;
    char dot1, dot2;
    std::stringstream ss(dateStr);
    ss >> d >> dot1 >> m >> dot2 >> y;
    return BirthDate(d, m, y);
}

int main() {
    std::vector<Student> students;
    std::ifstream file("students.txt");

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        
        std::stringstream ss(line);
        std::string first, middle, last, dateStr;
        int height;
        double mass;

        // Parsing name: "Last First Middle"
        // But task says "Сидоров Павел Владимирович" which is "Last First Middle"
        // Let's assume name is 3 words.
        ss >> first >> middle >> last >> dateStr >> height >> mass;
        
        Student s;
        s.name = first + " " + middle + " " + last;
        s.birthDate = parseDate(dateStr);
        s.height = height;
        s.mass = mass;
        
        students.push_back(s);
    }
    file.close();

    int n = students.size();
    std::cout << "Total students: " << n << std::endl << std::endl;

    // --- Data extraction for templates ---
    // For templates, we need arrays or vectors of the raw values
    // Note: for BirthDate, we'll use the objects directly since we implemented operators
    
    // 1. BirthDate (using the objects directly in templates)
    // To use templates easily with vectors/arrays, let's get them into a simple array for simplicity
    std::vector<BirthDate> dates;
    for(int i=0; i<n; ++i) dates.push_back(students[i].birthDate);
    
    // 2. Height
    std::vector<int> heights;
    for(int i=0; i<n; ++i) heights.push_back(students[i].height);
    
    // 3. Mass
    std::vector<double> masses;
    for(int i=0; i<n; ++i) masses.push_back(students[i].mass);

    // --- Statistics ---

    // BirthDate stats
    // Note: avgValue for dates is not strictly defined, so we'll just print min/max for dates
    // and maybe skip avg for date to keep it simple like a student would.
    std::cout << "--- Birth Dates ---" << std::endl;
    std::cout << "Min: " << minValue(dates.data(), n) << std::endl;
    std::cout << "Max: " << maxValue(dates.data(), n) << std::endl;
    // We don't compute average for dates to avoid complex math

    // Height stats
    std::cout << "\n--- Height ---" << std::endl;
    std::cout << "Min: " << minValue(heights.data(), n) << std::endl;
    std::cout << "Max: " << maxValue(heights.data(), n) << std::endl;
    std::cout << "Avg: " << avgValue(heights.data(), n) << std::endl;
    // For range of int, we'll use the template
    // (Note: valueRange template in templates.h returns double)
    std::cout << "Range: " << valueRange(heights.data(), n) << std::endl;

    // Mass stats
    std::cout << "\n--- Mass ---" << std::endl;
    std::cout << "Min: " << minValue(masses.data(), n) << std::endl;
    std::cout << "Max: " << maxValue(masses.data(), n) << std::endl;
    std::cout << "Avg: " << std::fixed << std::setprecision(1) << avgValue(masses.data(), n) << std::endl;
    std::cout << "Range: " << valueRange(masses.data(), n) << std::endl;

    // --- Normal Ranges (Example thresholds) ---
    // Age: let's use year as proxy for simplicity.
    // Normal Height: 120 - 180
    // Normal Mass: 30.0 - 70.0
    
    int h_min = 120, h_max = 180;
    double m_min = 30.0, m_max = 70.0;

    std::cout << "\n--- Normal Ranges Stats ---" << std::endl;
    std::cout << "Height in range [120, 180]: " << countInRange(heights.data(), n, h_min, h_max) << std::endl;
    std::cout << "Mass in range [30.0, 70.0]: " << countInRange(masses.data(), n, m_min, m_max) << std::endl;

    // --- List of students not in range ---
    std::cout << "\n--- Students outside normal ranges ---" << std::endl;
    bool found_outlier = false;
    for(int i=0; i<n; ++i) {
        bool h_ok = isInRange(students[i].height, h_min, h_max);
        bool m_ok = isInRange(students[i].mass, m_min, m_max);
        
        if (!h_ok || !m_ok) {
            std::cout << students[i].name 
                      << " (H: " << students[i].height << ", M: " << students[i].mass << ")" 
                      << std::endl;
            found_outlier = true;
        }
    }
    if (!found_outlier) {
        std::cout << "None" << std::endl;
    }

    return 0;
}
