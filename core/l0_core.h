#pragma once
#include <vector>
#include "../LevelZeroSDK/1.24.0/include/level_zero/ze_api.h"
#include "utils.h"

class L0Manager {
public:
    L0Manager();
    ~L0Manager();

    void init();
    
    ze_driver_handle_t getDriver() const { return driverHandle; }
    ze_device_handle_t getDevice() const { return device; }
    ze_context_handle_t getContext() const { return context; }

    // Placeholder for finding specific queue group properties
    uint32_t findQueueGroup(ze_command_queue_group_property_flags_t flags);

private:
    ze_driver_handle_t driverHandle = nullptr;
    ze_device_handle_t device = nullptr;
    ze_context_handle_t context = nullptr;

    bool initialized = false;
};
