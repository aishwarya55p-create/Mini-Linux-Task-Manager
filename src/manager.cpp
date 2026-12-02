#include "manager.h"
#include "process.h"
#include "cpu.h"
#include "memory.h"

#include <iostream>
#include <iomanip>
#include <csignal>
#include <vector>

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

        else {
            cout << "Invalid choice.\n";
        }
    }
}
