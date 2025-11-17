#include "l0_core.h"
#include <iostream>

L0Manager::L0Manager() {
    // Constructor
}

L0Manager::~L0Manager() {
    if (context) {
        check(zeContextDestroy(context), "zeContextDestroy");
    }
    // Driver and device handles are managed by the Level Zero loader
}

void L0Manager::init() {
    if (initialized) return;

    check(zeInit(ZE_INIT_FLAG_GPU_ONLY), "zeInit");

    uint32_t driverCount = 1;
    check(zeDriverGet(&driverCount, &driverHandle), "zeDriverGet");

    uint32_t deviceCount = 1;
    check(zeDeviceGet(driverHandle, &deviceCount, &device), "zeDeviceGet");

    ze_device_properties_t deviceProps = {};
    deviceProps.stype = ZE_STRUCTURE_TYPE_DEVICE_PROPERTIES;
    check(zeDeviceGetProperties(device, &deviceProps), "zeDeviceGetProperties");
    std::cout << "Device Found: " << deviceProps.name << std::endl;

    ze_context_desc_t contextDesc = {};
    contextDesc.stype = ZE_STRUCTURE_TYPE_CONTEXT_DESC;
    contextDesc.pNext = nullptr;
    contextDesc.flags = 0;
    check(zeContextCreate(driverHandle, &contextDesc, &context), "zeContextCreate");

    initialized = true;
    std::cout << "L0 Core Initialized." << std::endl;
}

uint32_t L0Manager::findQueueGroup(ze_command_queue_group_property_flags_t flags) {
    uint32_t queueGroupCount = 0;
    check(zeDeviceGetCommandQueueGroupProperties(device, &queueGroupCount, nullptr), "GetQueueGroupProps count");
    
    std::vector<ze_command_queue_group_properties_t> queueGroupProps(queueGroupCount);
    for(uint32_t i=0; i<queueGroupCount; ++i) {
        queueGroupProps[i].stype = ZE_STRUCTURE_TYPE_COMMAND_QUEUE_GROUP_PROPERTIES;
    }
    check(zeDeviceGetCommandQueueGroupProperties(device, &queueGroupCount, queueGroupProps.data()), "GetQueueGroupProps props");

    for (uint32_t i = 0; i < queueGroupCount; ++i) {
        if (queueGroupProps[i].flags & flags) {
            return i;
        }
    }

    return UINT32_MAX; // Not found
}
