#include "cpuFunctions.h"
#include "ramFunctions.h"
#include <thread>

int main() {
    std::thread cpu(printCpuUsages);
    std::thread ram(printRamUsages);
    cpu.join();
    ram.join();
    return 0;
}