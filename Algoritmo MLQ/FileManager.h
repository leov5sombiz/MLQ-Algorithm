#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <vector>
#include <fstream>
#include <sstream>
#include "Process.h"

using namespace std;

class FileManager {
public:
    static vector <Process> readProcesses(const string& filename) {
        vector <Process> processes;
        ifstream file(filename);
        string line;

        while (getline(file, line)) {
            if (line.empty() || line[0] == '#') continue;

            stringstream ss(line);
            string label; int bt, at, q, pr;
            char sep;

            getline(ss, label, ';');
            ss >> bt >> sep >> at >> sep >> q >> sep >> pr;

            processes.emplace_back(label, bt, at, q, pr);
        }
        return processes;
    }
};

#endif
