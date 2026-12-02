#pragma once

#ifndef MANAGER_H
#define MANAGER_H

#include "process.h"
#include <vector>

void displayProcesses(const std::vector<ProcessInfo>& processes);

void runTaskManager();

bool terminateProcess(int pid);

#endif
