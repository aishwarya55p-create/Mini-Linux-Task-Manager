#include "cpu.h"
#include <fstream>
#include <sstream>
#include <map>
#include <string>

using namespace std;

struct CpuData {
    unsigned long long processTime;
    unsigned long long systemTime;
};

static map<int, CpuData> previousData;

unsigned long long getSystemCpuTime() {
    ifstream file("/proc/stat");

    string cpu;
    unsigned long long value, total = 0;

    file >> cpu;

    if (cpu != "cpu")
        return 0;

    // Read the first 8 CPU counters
    for (int i = 0; i < 8; i++) {
        if (!(file >> value))
            break;
        total += value;
    }

    return total;
}

unsigned long long getProcessCpuTime(int pid) {
    string path = "/proc/" + to_string(pid) + "/stat";

    ifstream file(path);

    if (!file.is_open())
        return 0;

    string line;
    getline(file, line);

    size_t end = line.rfind(')');

    if (end == string::npos)
        return 0;

    istringstream stream(line.substr(end + 2));

    string temp;

    unsigned long long utime, stime;

    // Skip fields 4 to 13
    for (int i = 0; i < 10; i++) {
        if (!(stream >> temp))
            return 0;
    }

    if (!(stream >> utime >> stime))
        return 0;

    return utime + stime;
}

double getCpuUsage(int pid) {
    unsigned long long processTime = getProcessCpuTime(pid);
    unsigned long long systemTime = getSystemCpuTime();

    if (processTime == 0 || systemTime == 0)
        return 0.0;

    if (previousData.find(pid) == previousData.end()) {
        previousData[pid] = {processTime, systemTime};
        return 0.0;
    }

    unsigned long long processDiff =
        processTime - previousData[pid].processTime;

    unsigned long long systemDiff =
        systemTime - previousData[pid].systemTime;

    previousData[pid] = {processTime, systemTime};

    if (systemDiff == 0)
        return 0.0;

    return (double)processDiff / systemDiff * 100.0;
}
