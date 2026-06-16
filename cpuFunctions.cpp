#include "cpuFunctions.h"

#include <fstream>
#include <print>
#include <string>
#include <sstream>
#include <thread>
#include <chrono>

CpuSnapshot readCpuUsages() {
    std::ifstream file("/proc/stat");
    std::string line;
    std::getline(file, line);
    std::istringstream ss(line);
    std::string label;
    long user, nice, system, idle, iowait, irq, softirq;
    ss >> label >> user >> nice >> system >> idle >> iowait >> irq >> softirq;
    return {(user + nice + system + idle + iowait + irq + softirq),
            (idle + iowait)};
};
void printCpuUsages() {
    auto lastread = readCpuUsages();
    while (true) {
        std::this_thread::sleep_for(std::chrono::milliseconds(1500));
        auto currentread = readCpuUsages();
        long deltaTotal = currentread.total - lastread.total;
        long deltaIdle = currentread.idle - lastread.idle;
        double cpuUsage = (((double)(deltaTotal - deltaIdle)) / ((double)(deltaTotal)) * 100);
        std::print("CPU: {:.1f}%\n--------------------\n", cpuUsage);
        lastread = currentread;
    }
}