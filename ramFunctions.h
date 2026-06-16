#pragma once

struct RamSnapshot {
    long total;
    long available;
    long swapTotal;
    long swapAvailable;
};
RamSnapshot readRamUsages();
void printRamUsages();