
#include "cpu.h"
#include <fstream>
#include <sstream>
#include <map>
#include <string>
#include <chrono>
#include <thread>
#include <utility>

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

double getOverallCpuUsage() {
    auto readCpu = []() {
        ifstream file("/proc/stat");

        string cpu;
        unsigned long long user, nice, system, idle;
        unsigned long long iowait, irq, softirq, steal;

        if (!(file >> cpu >> user >> nice >> system >> idle
                   >> iowait >> irq >> softirq >> steal)) {
            return pair<unsigned long long, unsigned long long>{0, 0};
        }

        unsigned long long total =
            user + nice + system + idle + iowait +
            irq + softirq + steal;

        unsigned long long idleTotal = idle + iowait;

        return make_pair(total, idleTotal);
    };

    auto first = readCpu();

    this_thread::sleep_for(chrono::seconds(1));

    auto second = readCpu();

    unsigned long long totalDiff = second.first - first.first;
    unsigned long long idleDiff = second.second - first.second;

    if (totalDiff == 0)
        return 0.0;

    return 100.0 * (totalDiff - idleDiff) / totalDiff;
}

