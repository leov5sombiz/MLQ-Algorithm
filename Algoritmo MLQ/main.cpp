#include <iostream>
#include "FileManager.h"
#include "MLQScheduler.h"

int main() {
    string inputFile = "mlq001.txt";
    string outputFile = "resultado.txt";

    vector <Process> processes = FileManager::readProcesses(inputFile);

    MLQScheduler scheduler(processes);
    scheduler.run();
    scheduler.printResults(outputFile);

    cout << "\nSimulación completada. Resultados guardados en " << outputFile << endl;
    return 0;
}
