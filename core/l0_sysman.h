#pragma once
#include "../LevelZeroSDK/1.24.0/include/level_zero/ze_api.h"
#include "../LevelZeroSDK/1.24.0/include/level_zero/zes_api.h"
#include "l0_core.h"

class SysmanManager {
public:
    SysmanManager(L0Manager& l0_manager);
    ~SysmanManager();

    void init();

    // Placeholder functions for Sysman features
    void printPower();
    void printTemperature();
    void printFrequency();
    void printRasErrors();

    // Placeholder for control functions
    void setPowerLimit(double limit);
    void setFrequencyRange(double min_freq, double max_freq);
    
    // Check if power control is available
    bool hasPowerDomains();

private:
    L0Manager& l0_manager;
    zes_device_handle_t sysman_device_handle = nullptr;
    bool initialized = false;
};
