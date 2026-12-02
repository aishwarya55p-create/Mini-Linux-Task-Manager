#include "process.h"
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <dirent.h>
#include <cctype>

using namespace std;

vector<int> listProcessIds() {
    vector<int> pids;

    DIR* dir = opendir("/proc");

    if (dir == nullptr)
        return pids;

    struct dirent* entry;

    while ((entry = readdir(dir)) != nullptr) {
        string name = entry->d_name;

        bool numeric = !name.empty();

        for (char c : name) {
            if (!isdigit(static_cast<unsigned char>(c))) {
                numeric = false;
                break;
            }
        }

        if (numeric) {
            try {
                pids.push_back(stoi(name));
            }
            catch (...) {}
        }
    }

    closedir(dir);
    return pids;
}

bool readProcessInfo(int pid, ProcessInfo& process) {
    string path = "/proc/" + to_string(pid) + "/stat";

    ifstream file(path);

    if (!file.is_open())
        return false;

    string line;
    getline(file, line);

    size_t start = line.find('(');
    size_t end = line.rfind(')');

    if (start == string::npos || end == string::npos)
        return false;

    process.pid = pid;
    process.name = line.substr(start + 1, end - start - 1);

    istringstream stream(line.substr(end + 2));

    stream >> process.state;

    string temp;

    for (int i = 0; i < 14; i++) {
        if (!(stream >> temp))
            return false;
    }

    if (!(stream >> process.priority))
        return false;

    return true;
}
