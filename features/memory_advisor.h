#pragma once
#include "../core/l0_core.h"

class MemoryAdvisor {
public:
    MemoryAdvisor(L0Manager& manager);

    // The original stress test, now as a feature
    void runBandwidthStressTest();

    // Placeholder for USM benchmark (Idea 7)
    void benchmarkUsmTypes();

private:
    L0Manager& l0_manager;
};
