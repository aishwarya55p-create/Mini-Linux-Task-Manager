
#include "manager.h"
#include "process.h"
#include "cpu.h"
#include "memory.h"

#include <iostream>
#include <iomanip>
#include <csignal>
#include <vector>
#include <chrono>
#include <thread>
#include <algorithm>
#include <cctype>
#include <string>

using namespace std;

void showProcessTable() {

    vector<int> pids = listProcessIds();

    cout << "\n========== MINI LINUX TASK MANAGER ==========\n";

    cout << left
         << setw(10) << "PID"
         << setw(22) << "NAME"
         << setw(12) << "CPU%"
         << setw(14) << "MEMORY MB"
         << setw(10) << "STATE"
         << setw(10) << "PRIORITY"
         << endl;

    for (int pid : pids) {

        ProcessInfo process;

        if (!readProcessInfo(pid, process))
            continue;

        double cpu = getCpuUsage(pid);
        double memory = getMemoryMB(pid);

        cout << left
             << setw(10) << process.pid
             << setw(22) << process.name.substr(0, 20)
             << setw(12) << fixed << setprecision(2) << cpu
             << setw(14) << memory
             << setw(10) << process.state
             << setw(10) << process.priority
             << endl;
    }
}

void liveMonitor() {

    cout << "\nStarting Live CPU and Memory Monitor...\n";
    cout << "Updating every 2 seconds for 10 readings.\n";

    for (int i = 0; i < 10; i++) {

        cout << "\033[2J\033[H";

        cout << "========================================\n";
        cout << "       LIVE SYSTEM PROCESS MONITOR\n";
        cout << "========================================\n";

        cout << "Reading " << i + 1 << " of 10\n";

        showProcessTable();

        if (i < 9) {
            this_thread::sleep_for(chrono::seconds(2));
        }
    }

    cout << "\nLive monitoring completed.\n";
    cout << "Returning to main menu...\n";
}

void searchProcess() {

    string searchKey;

    cout << "\nEnter PID or process name to search: ";
    cin >> searchKey;

    string searchLower = searchKey;

    transform(searchLower.begin(), searchLower.end(),
              searchLower.begin(),
              [](unsigned char c) { return tolower(c); });

    vector<int> pids = listProcessIds();

    bool found = false;

    cout << "\n========== SEARCH RESULTS ==========\n";

    cout << left
         << setw(10) << "PID"
         << setw(22) << "NAME"
         << setw(12) << "CPU%"
         << setw(14) << "MEMORY MB"
         << setw(10) << "STATE"
         << setw(10) << "PRIORITY"
         << endl;

    for (int pid : pids) {

        ProcessInfo process;

        if (!readProcessInfo(pid, process))
            continue;

        string nameLower = process.name;

        transform(nameLower.begin(), nameLower.end(),
                  nameLower.begin(),
                  [](unsigned char c) { return tolower(c); });

        bool matches =
            (to_string(pid) == searchKey) ||
            (nameLower.find(searchLower) != string::npos);

        if (matches) {

            found = true;

            cout << left
                 << setw(10) << process.pid
                 << setw(22) << process.name.substr(0, 20)
                 << setw(12) << fixed << setprecision(2)
                 << getCpuUsage(pid)
                 << setw(14) << getMemoryMB(pid)
                 << setw(10) << process.state
                 << setw(10) << process.priority
                 << endl;
        }
    }

    if (!found) {
        cout << "No matching process found.\n";
    }
}


void sortProcesses() {

    vector<ProcessInfo> processes;
    vector<int> pids = listProcessIds();

    cout << "\nSort Processes By:\n";
    cout << "1. CPU Usage (Highest First)\n";
    cout << "2. Memory Usage (Highest First)\n";
    cout << "3. PID (Ascending Order)\n";

    int sortChoice;
    cout << "Enter your choice: ";
    cin >> sortChoice;

    if (sortChoice < 1 || sortChoice > 3) {
        cout << "Invalid sorting choice.\n";
        return;
    }

    for (int pid : pids) {
        ProcessInfo process;

        if (readProcessInfo(pid, process)) {
            processes.push_back(process);
            getCpuUsage(pid); // First CPU sample
        }
    }

    if (sortChoice == 1) {
        cout << "\nCalculating CPU usage...\n";
        this_thread::sleep_for(chrono::seconds(1));
    }

    struct SortRow {
        ProcessInfo process;
        double cpu;
        double memory;
    };

    vector<SortRow> rows;

    for (const auto& process : processes) {
        double cpu = getCpuUsage(process.pid);
        double memory = getMemoryMB(process.pid);

        rows.push_back({process, cpu, memory});
    }

    if (sortChoice == 1) {
        sort(rows.begin(), rows.end(),
             [](const SortRow& a, const SortRow& b) {
                 return a.cpu > b.cpu;
             });
    }
    else if (sortChoice == 2) {
        sort(rows.begin(), rows.end(),
             [](const SortRow& a, const SortRow& b) {
                 return a.memory > b.memory;
             });
    }
    else {
        sort(rows.begin(), rows.end(),
             [](const SortRow& a, const SortRow& b) {
                 return a.process.pid < b.process.pid;
             });
    }

    cout << "\n========== SORTED PROCESS LIST ==========\n";

    cout << left
         << setw(10) << "PID"
         << setw(22) << "NAME"
         << setw(12) << "CPU%"
         << setw(14) << "MEMORY MB"
         << setw(10) << "STATE"
         << setw(10) << "PRIORITY"
         << endl;

    for (const auto& row : rows) {
        cout << left
             << setw(10) << row.process.pid
             << setw(22) << row.process.name.substr(0, 20)
             << setw(12) << fixed << setprecision(2) << row.cpu
             << setw(14) << row.memory
             << setw(10) << row.process.state
             << setw(10) << row.process.priority
             << endl;
    }
}

void showSystemSummary() {

    cout << "\n========== SYSTEM RESOURCE SUMMARY ==========\n";

    cout << "\nCalculating overall CPU usage...\n";
    double cpu = getOverallCpuUsage();

    double totalMemory = getTotalMemoryMB();
    double availableMemory = getAvailableMemoryMB();
    double usedMemory = getUsedMemoryMB();

    cout << fixed << setprecision(2);

    cout << "\nCPU Usage       : " << cpu << " %\n";

    cout << "\nTotal RAM       : " << totalMemory << " MB\n";
    cout << "Used RAM        : " << usedMemory << " MB\n";
    cout << "Available RAM   : " << availableMemory << " MB\n";

    if (totalMemory > 0) {
        cout << "RAM Usage       : "
             << (usedMemory / totalMemory) * 100 << " %\n";
    }

    cout << "\n=============================================\n";
}
bool terminateProcess(int pid) {

    if (pid <= 1) {
        cout << "Invalid or protected PID.\n";
        return false;
    }

    if (kill(pid, SIGTERM) == 0) {
        cout << "Termination signal sent successfully.\n";
        return true;
    }

    perror("Termination failed");
    return false;
}

void runTaskManager() {

    int choice;

    while (true) {

        cout << "\n========== TASK MANAGER MENU ==========\n";
        cout << "1. Display Process List\n";
        cout << "2. Refresh Process List\n";
        cout << "3. Terminate Process\n";
        cout << "4. Exit\n";
        cout << "5. Live CPU and Memory Monitoring\n";
        cout << "6. Search Process by PID or Name\n";
        cout << "7. Sort Processes\n";
        cout << "8. System Resource Summary\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1 || choice == 2) {
            showProcessTable();
        }

        else if (choice == 3) {

            int pid;

            cout << "Enter PID: ";
            cin >> pid;

            char confirm;

            cout << "Confirm termination? (y/n): ";
            cin >> confirm;

            if (confirm == 'y' || confirm == 'Y')
                terminateProcess(pid);
            else
                cout << "Cancelled.\n";
        }

        else if (choice == 4) {
            cout << "Exiting Task Manager.\n";
            break;
        }

        else if (choice == 5) {
            liveMonitor();
        }

        else if (choice == 6) {
            searchProcess();
        }
        else if (choice == 7) {
    sortProcesses();
}
else if (choice == 8) {
    showSystemSummary();
}

        else {
            cout << "Invalid choice.\n";
        }
    }
}

