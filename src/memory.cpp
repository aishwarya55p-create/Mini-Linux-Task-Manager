#include "memory.h"
#include <fstream>
#include <string>
#include <cstdio>

using namespace std;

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
