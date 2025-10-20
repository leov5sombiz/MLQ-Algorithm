// MLQScheduler.h
#ifndef MLQSCHEDULER_H
#define MLQSCHEDULER_H

#include <vector>
#include <queue>
#include <algorithm>
#include <fstream>
#include <iostream>
#include "Process.h"

using namespace std;

class MLQScheduler {
private:
    vector<Process> processes;
    vector<Process> completed;
    int currentTime = 0;

public:
    MLQScheduler(vector<Process> procs) : processes(procs) {}

    void run() {
        vector<Process> q1, q2, q3;

        // Clasificar procesos según la cola
        for (auto& p : processes) {
            if (p.queue == 1) q1.push_back(p);
            else if (p.queue == 2) q2.push_back(p);
            else q3.push_back(p);
        }

        // Ordenar por arrival time
        sort(q1.begin(), q1.end(), [](auto& a, auto& b){ return a.arrivalTime < b.arrivalTime; });
        sort(q2.begin(), q2.end(), [](auto& a, auto& b){ return a.arrivalTime < b.arrivalTime; });
        sort(q3.begin(), q3.end(), [](auto& a, auto& b){ return a.arrivalTime < b.arrivalTime; });

        // Ejecutar colas en orden de prioridad
        executeRR(q1, 1);
        executeRR(q2, 3);
        executeSJF(q3);
    }

    void executeRR(vector<Process>& procQueue, int quantum) {
    std::queue<Process*> ready;
    int index = 0;

    while (index < procQueue.size() || !ready.empty()) {
        while (index < procQueue.size() && procQueue[index].arrivalTime <= currentTime) {
            ready.push(&procQueue[index]);
            index++;
        }

        if (ready.empty()) {
            currentTime++;
            continue;
        }

        Process* p = ready.front(); ready.pop();

        if (p->responseTime == -1) p->responseTime = currentTime - p->arrivalTime;

        int timeUsed = min(quantum, p->remainingTime);

        // 🔹 Mostrar el proceso que se está ejecutando
        for (int i = 0; i < timeUsed; ++i) {
            cout << "[Time " << currentTime + i << "] Ejecutando " << p->label
                 << " (RR" << quantum << ")" << endl;
        }

        p->remainingTime -= timeUsed;
        currentTime += timeUsed;

        while (index < procQueue.size() && procQueue[index].arrivalTime <= currentTime) {
            ready.push(&procQueue[index]);
            index++;
        }

        if (p->remainingTime == 0) {
            p->completionTime = currentTime;
            p->turnaroundTime = p->completionTime - p->arrivalTime;
            p->waitingTime = p->turnaroundTime - p->burstTime;
            completed.push_back(*p);
        } else {
            ready.push(p);
        }
    }
}

void executeSJF(vector<Process>& procQueue) {
    vector<Process*> ready;
    int index = 0;

    while (index < procQueue.size() || !ready.empty()) {
        while (index < procQueue.size() && procQueue[index].arrivalTime <= currentTime) {
            ready.push_back(&procQueue[index]);
            index++;
        }

        if (ready.empty()) {
            currentTime++;
            continue;
        }

        auto it = min_element(ready.begin(), ready.end(),
            [](Process* a, Process* b){ return a->burstTime < b->burstTime; });

        Process* p = *it;
        ready.erase(it);

        if (p->responseTime == -1) p->responseTime = currentTime - p->arrivalTime;

        // 🔹 Mostrar ejecución continua de SJF
        for (int i = 0; i < p->remainingTime; ++i) {
            cout << "[Time " << currentTime + i << "] Ejecutando " << p->label
                 << " (SJF)" << endl;
        }

        currentTime += p->remainingTime;
        p->remainingTime = 0;
        p->completionTime = currentTime;
        p->turnaroundTime = p->completionTime - p->arrivalTime;
        p->waitingTime = p->turnaroundTime - p->burstTime;

        completed.push_back(*p);
    }
}



    void printResults(const string& outputFile) {
        ofstream out(outputFile);
        double totalWT = 0, totalCT = 0, totalRT = 0, totalTAT = 0;

        cout << "# etiqueta; BT; AT; Q; Pr; WT; CT; RT; TAT\n";
        out << "# etiqueta; BT; AT; Q; Pr; WT; CT; RT; TAT\n";

        for (auto& p : completed) {
            cout << p.label << ";" << p.burstTime << ";" << p.arrivalTime << ";" << p.queue << ";" << p.priority
                 << ";" << p.waitingTime << ";" << p.completionTime << ";" << p.responseTime << ";" << p.turnaroundTime << "\n";

            out << p.label << ";" << p.burstTime << ";" << p.arrivalTime << ";" << p.queue << ";" << p.priority
                << ";" << p.waitingTime << ";" << p.completionTime << ";" << p.responseTime << ";" << p.turnaroundTime << "\n";

            totalWT += p.waitingTime;
            totalCT += p.completionTime;
            totalRT += p.responseTime;
            totalTAT += p.turnaroundTime;
        }

        int n = completed.size();
        cout << "WT=" << totalWT/n << "; CT=" << totalCT/n << "; RT=" << totalRT/n << "; TAT=" << totalTAT/n << ";\n";
        out << "WT=" << totalWT/n << "; CT=" << totalCT/n << "; RT=" << totalRT/n << "; TAT=" << totalTAT/n << ";\n";

        out.close();
    }

};

#endif
