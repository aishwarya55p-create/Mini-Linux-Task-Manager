#pragma once

#include <iostream>
#include <string>
#include <vector>

struct ProcessInfo {
    int pid;
    std::string name;
    double cpuPercent;
    double memoryMB;
    char state;
    int priority;
};
