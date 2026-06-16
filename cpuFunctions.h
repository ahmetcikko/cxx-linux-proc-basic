#pragma once

struct CpuSnapshot {
    long total;
    long idle;
};
CpuSnapshot readCpuUsages();
void printCpuUsages();