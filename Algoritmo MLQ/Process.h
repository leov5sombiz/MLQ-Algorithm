#ifndef PROCESS_H
#define PROCESS_H
#include <string>

using namespace std;

class Process {
public:
    string label;
    int burstTime;
    int arrivalTime;
    int queue;
    int priority;

    int remainingTime;
    int waitingTime;
    int completionTime;
    int responseTime;
    int turnaroundTime;
    bool started;

    Process(string l, int bt, int at, int q, int pr)
        : label(l), burstTime(bt), arrivalTime(at), queue(q), priority(pr),
          remainingTime(bt), waitingTime(0), completionTime(0),
          responseTime(-1), turnaroundTime(0), started(false) {}
};

#endif
