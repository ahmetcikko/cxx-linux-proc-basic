#include "ramFunctions.h"

#include <fstream>
#include <print>
#include <string>
#include <sstream>
#include <thread>
#include <chrono>

RamSnapshot readRamUsages() {
    RamSnapshot ramValues;
    std::ifstream file("/proc/meminfo");
    std::string line;
    while (std::getline(file, line)) {   
        std::istringstream ss(line);
        std::string key;
        long value;
        ss >> key >> value;
        int found = 0;
        if (key == "MemTotal:") {
            ramValues.total = value;
            found++;
        }
        else if (key == "MemAvailable:") {
            ramValues.available = value;
            found++;
        }
        else if (key == "SwapTotal:") {
            ramValues.swapTotal = value;
            found++;
        }
        else if (key == "SwapFree:") {
            ramValues.swapAvailable = value;
            found++;
        }
        if (found == 4) break;
    }
    return ramValues;
}
void printRamUsages() {
    constexpr double KB_TO_GB = 1024.0 * 1024.0;
    while (true) {
        auto currentRamUsages = readRamUsages();
        double ramUsed = ((double) (currentRamUsages.total - currentRamUsages.available)) / KB_TO_GB;
        double ramAvailable = ((double) currentRamUsages.available) / KB_TO_GB;
        double ramUsedPercentage = (ramUsed / ((double) (currentRamUsages.total) / KB_TO_GB)) * 100;
        double ramAvailablePercentage = (ramAvailable / ((double) (currentRamUsages.total) / KB_TO_GB)) * 100;
        std::print("RAM Used: {:.1f}GB - {:.1f}% / RAM Available: {:.1f}GB - {:.1f}%\n--------------------\n", ramUsed, ramUsedPercentage, ramAvailable, ramAvailablePercentage);
        double swapUsed = ((double) (currentRamUsages.swapTotal - currentRamUsages.swapAvailable)) / KB_TO_GB;
        double swapAvailable = ((double) currentRamUsages.swapAvailable) / KB_TO_GB;
        double swapUsedPercentage = (swapUsed / ((double) (currentRamUsages.swapTotal) / KB_TO_GB)) * 100;
        double swapAvailablePercentage = (swapAvailable / ((double) (currentRamUsages.swapTotal) / KB_TO_GB)) * 100;
        std::print("Swap Memory Used: {:.1f}GB - {:.1f}% / Swap Memory Available: {:.1f}GB - {:.1f}%\n--------------------\n", swapUsed, swapUsedPercentage, swapAvailable, swapAvailablePercentage);
        std::this_thread::sleep_for(std::chrono::milliseconds(1500));
    }
}
