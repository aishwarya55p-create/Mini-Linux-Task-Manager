#pragma once

#include <string>
#include <vector>

struct ProcessInfo {
    int pid;
    std::string name;
    double cpuPercent = 0.0;
    double memoryMB = 0.0;
    char state = '?';
    int priority = 0;
};

bool readProcessInfo(int pid, ProcessInfo& process);

std::vector<int> listProcessIds();
