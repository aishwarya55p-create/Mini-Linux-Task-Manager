
#include "memory.h"
#include <fstream>
#include <string>
#include <cstdio>

using namespace std;

// Get memory used by an individual process
double getMemoryMB(int pid) {

    string path = "/proc/" + to_string(pid) + "/status";

    ifstream file(path);

    if (!file.is_open())
        return 0.0;

    string line;

    while (getline(file, line)) {

        if (line.find("VmRSS:") == 0) {

            double memoryKB = 0;

            sscanf(line.c_str(), "VmRSS: %lf", &memoryKB);

            return memoryKB / 1024.0;
        }
    }

    return 0.0;
}

// Get total system memory
double getTotalMemoryMB() {

    ifstream file("/proc/meminfo");

    string label, unit;
    double value;

    while (file >> label >> value >> unit) {
        if (label == "MemTotal:")
            return value / 1024.0;
    }

    return 0.0;
}

// Get available system memory
double getAvailableMemoryMB() {

    ifstream file("/proc/meminfo");

    string label, unit;
    double value;

    while (file >> label >> value >> unit) {
        if (label == "MemAvailable:")
            return value / 1024.0;
    }

    return 0.0;
}

// Calculate used system memory
double getUsedMemoryMB() {

    double total = getTotalMemoryMB();
    double available = getAvailableMemoryMB();

    if (total <= 0)
        return 0.0;

    return total - available;
}

