#include "memory_advisor.h"
#include <iostream>
#include <vector>
#include <chrono>

MemoryAdvisor::MemoryAdvisor(L0Manager& manager) : l0_manager(manager) {}

void MemoryAdvisor::runBandwidthStressTest() {
    ze_context_handle_t context = l0_manager.getContext();
    ze_device_handle_t device = l0_manager.getDevice();

    if (!context || !device) {
        std::cerr << "MemoryAdvisor Error: L0Manager not initialized." << std::endl;
        return;
    }
    std::cout << "\n--- Running Bandwidth Stress Test ---" << std::endl;

    // --- Find max allocatable memory ---
    size_t bufferSize = 16LL * 1024 * 1024 * 1024; // Start with 16GB
    void* sharedBuffer = nullptr;
    ze_host_mem_alloc_desc_t hostDesc = {};
    hostDesc.stype = ZE_STRUCTURE_TYPE_HOST_MEM_ALLOC_DESC;
    hostDesc.pNext = nullptr;
    hostDesc.flags = 0;
    ze_device_mem_alloc_desc_t deviceDesc = {};
    deviceDesc.stype = ZE_STRUCTURE_TYPE_DEVICE_MEM_ALLOC_DESC;
    deviceDesc.pNext = nullptr;
    deviceDesc.flags = 0;
    deviceDesc.ordinal = 0;

    while (bufferSize > 0) {
        std::cout << "Trying to allocate " << bufferSize / (1024 * 1024) << " MB..." << std::endl;
        if (ZE_RESULT_SUCCESS == zeMemAllocShared(context, &deviceDesc, &hostDesc, bufferSize, 1, device, &sharedBuffer)) {
            std::cout << "Successfully allocated " << bufferSize / (1024 * 1024) << " MB!" << std::endl;
            break;
        }
        bufferSize -= (1LL * 1024 * 1024 * 1024); // Decrease by 1GB
    }
    if (sharedBuffer == nullptr) { std::cerr << "Could not allocate enough shared memory." << std::endl; return; }

    // --- Find copy engines ---
    uint32_t copyOrdinal = l0_manager.findQueueGroup(ZE_COMMAND_QUEUE_GROUP_PROPERTY_FLAG_COPY);
     if (copyOrdinal == UINT32_MAX) { std::cerr << "No copy engine found." << std::endl; return; }
    std::cout << "Found copy engine at ordinal " << copyOrdinal << std::endl;

    // --- Create Command Queue and List ---
    ze_command_queue_handle_t cmdQueue;
    ze_command_list_handle_t cmdList;
    ze_command_queue_desc_t cmdQueueDesc = {};
    cmdQueueDesc.stype = ZE_STRUCTURE_TYPE_COMMAND_QUEUE_DESC;
    cmdQueueDesc.pNext = nullptr;
    cmdQueueDesc.ordinal = copyOrdinal;
    cmdQueueDesc.index = 0;
    cmdQueueDesc.flags = 0;
    cmdQueueDesc.mode = ZE_COMMAND_QUEUE_MODE_ASYNCHRONOUS;
    cmdQueueDesc.priority = ZE_COMMAND_QUEUE_PRIORITY_NORMAL;
    check(zeCommandQueueCreate(context, device, &cmdQueueDesc, &cmdQueue), "zeCommandQueueCreate");

    ze_command_list_desc_t cmdListDesc = {};
    cmdListDesc.stype = ZE_STRUCTURE_TYPE_COMMAND_LIST_DESC;
    cmdListDesc.pNext = nullptr;
    cmdListDesc.commandQueueGroupOrdinal = copyOrdinal;
    cmdListDesc.flags = 0;
    check(zeCommandListCreate(context, device, &cmdListDesc, &cmdList), "zeCommandListCreate");

    long long iteration = 0;
    size_t halfSize = bufferSize / 2;
    void* ptrA = sharedBuffer;
    void* ptrB = static_cast<uint8_t*>(sharedBuffer) + halfSize;

    std::cout << "Starting memory bandwidth stress. Press Ctrl+C to stop." << std::endl;

    while (true) {
        check(zeCommandListReset(cmdList), "Reset");

        auto start = std::chrono::high_resolution_clock::now();

        check(zeCommandListAppendMemoryCopy(cmdList, ptrB, ptrA, halfSize, nullptr, 0, nullptr), "AppendCopy A->B");
        check(zeCommandListAppendMemoryCopy(cmdList, ptrA, ptrB, halfSize, nullptr, 0, nullptr), "AppendCopy B->A");

        check(zeCommandListClose(cmdList), "Close");
        check(zeCommandQueueExecuteCommandLists(cmdQueue, 1, &cmdList, nullptr), "Exec");
        check(zeCommandQueueSynchronize(cmdQueue, UINT64_MAX), "Sync");
        
        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsed = end - start;

        double dataMoved = 2.0 * static_cast<double>(halfSize) * 2.0; // A->B and B->A
        double bandwidth_gb_s = dataMoved / elapsed.count() / (1024.0 * 1024.0 * 1024.0);
        
        std::cout << "Loop #" << ++iteration << " | Throughput: " << bandwidth_gb_s << " GB/s" << std::endl;
    }

    // Cleanup
    check(zeMemFree(context, sharedBuffer), "zeMemFree");
    check(zeCommandListDestroy(cmdList), "zeCommandListDestroy");
    check(zeCommandQueueDestroy(cmdQueue), "zeCommandQueueDestroy");
}

void MemoryAdvisor::benchmarkUsmTypes() {
    std::cout << "\n--- Benchmarking USM Types (Host, Device, Shared) ---" << std::endl;
    
    ze_context_handle_t context = l0_manager.getContext();
    ze_device_handle_t device = l0_manager.getDevice();
    
    if (!context || !device) {
        std::cerr << "MemoryAdvisor Error: L0Manager not initialized." << std::endl;
        return;
    }
    
    const size_t testSize = 256 * 1024 * 1024; // 256 MB test
    const int iterations = 10;
    
    // Get compute queue
    uint32_t computeOrdinal = l0_manager.findQueueGroup(ZE_COMMAND_QUEUE_GROUP_PROPERTY_FLAG_COMPUTE);
    if (computeOrdinal == UINT32_MAX) {
        std::cerr << "No compute engine found." << std::endl;
        return;
    }
    
    // Create command queue and list
    ze_command_queue_handle_t cmdQueue;
    ze_command_list_handle_t cmdList;
    ze_command_queue_desc_t queueDesc = {};
    queueDesc.stype = ZE_STRUCTURE_TYPE_COMMAND_QUEUE_DESC;
    queueDesc.pNext = nullptr;
    queueDesc.ordinal = computeOrdinal;
    queueDesc.index = 0;
    queueDesc.flags = 0;
    queueDesc.mode = ZE_COMMAND_QUEUE_MODE_ASYNCHRONOUS;
    queueDesc.priority = ZE_COMMAND_QUEUE_PRIORITY_NORMAL;
    check(zeCommandQueueCreate(context, device, &queueDesc, &cmdQueue), "zeCommandQueueCreate");
    
    ze_command_list_desc_t listDesc = {};
    listDesc.stype = ZE_STRUCTURE_TYPE_COMMAND_LIST_DESC;
    listDesc.pNext = nullptr;
    listDesc.commandQueueGroupOrdinal = computeOrdinal;
    listDesc.flags = 0;
    check(zeCommandListCreate(context, device, &listDesc, &cmdList), "zeCommandListCreate");
    
    // Create event pool for timing
    ze_event_pool_desc_t eventPoolDesc = {};
    eventPoolDesc.stype = ZE_STRUCTURE_TYPE_EVENT_POOL_DESC;
    eventPoolDesc.pNext = nullptr;
    eventPoolDesc.count = 10;
    eventPoolDesc.flags = ZE_EVENT_POOL_FLAG_KERNEL_TIMESTAMP;
    ze_event_pool_handle_t eventPool;
    check(zeEventPoolCreate(context, &eventPoolDesc, 1, &device, &eventPool), "zeEventPoolCreate");
    
    // Test each memory type
    std::vector<std::string> memTypes = {"Host", "Device", "Shared"};
    std::vector<void*> buffers(3, nullptr);
    
    // Allocate Host memory
    ze_host_mem_alloc_desc_t hostDesc = {};
    hostDesc.stype = ZE_STRUCTURE_TYPE_HOST_MEM_ALLOC_DESC;
    hostDesc.pNext = nullptr;
    hostDesc.flags = 0;
    check(zeMemAllocHost(context, &hostDesc, testSize, 1, &buffers[0]), "zeMemAllocHost");
    
    // Allocate Device memory
    ze_device_mem_alloc_desc_t deviceDesc = {};
    deviceDesc.stype = ZE_STRUCTURE_TYPE_DEVICE_MEM_ALLOC_DESC;
    deviceDesc.pNext = nullptr;
    deviceDesc.flags = 0;
    deviceDesc.ordinal = 0;
    check(zeMemAllocDevice(context, &deviceDesc, testSize, 1, device, &buffers[1]), "zeMemAllocDevice");
    
    // Allocate Shared memory
    check(zeMemAllocShared(context, &deviceDesc, &hostDesc, testSize, 1, device, &buffers[2]), "zeMemAllocShared");
    
    std::cout << "\nMemory Type Comparison (Copy Performance):" << std::endl;
    std::cout << "Test Size: " << testSize / (1024*1024) << " MB" << std::endl;
    
    for (int type = 0; type < 3; ++type) {
        double totalTime = 0.0;
        
        for (int iter = 0; iter < iterations; ++iter) {
            check(zeCommandListReset(cmdList), "zeCommandListReset");
            
            auto start = std::chrono::high_resolution_clock::now();
            
            // Perform memory fill operation
            uint8_t pattern = 0xAB;
            check(zeCommandListAppendMemoryFill(cmdList, buffers[static_cast<size_t>(type)], &pattern, 1, testSize, nullptr, 0, nullptr), "zeCommandListAppendMemoryFill");
            
            check(zeCommandListClose(cmdList), "zeCommandListClose");
            check(zeCommandQueueExecuteCommandLists(cmdQueue, 1, &cmdList, nullptr), "zeCommandQueueExecuteCommandLists");
            check(zeCommandQueueSynchronize(cmdQueue, UINT64_MAX), "zeCommandQueueSynchronize");
            
            auto end = std::chrono::high_resolution_clock::now();
            std::chrono::duration<double> elapsed = end - start;
            totalTime += elapsed.count();
        }
        
        double avgTime = totalTime / iterations;
        double bandwidth = (testSize / avgTime) / (1024.0 * 1024.0 * 1024.0);
        
        std::cout << "  " << memTypes[static_cast<size_t>(type)] << " Memory:" << std::endl;
        std::cout << "    Average Time: " << avgTime * 1000.0 << " ms" << std::endl;
        std::cout << "    Bandwidth: " << bandwidth << " GB/s" << std::endl;
    }
    
    // Recommendations
    std::cout << "\nRecommendations:" << std::endl;
    std::cout << "  - Use Device memory for GPU-only data (highest bandwidth)" << std::endl;
    std::cout << "  - Use Shared memory for data accessed by both CPU and GPU" << std::endl;
    std::cout << "  - Use Host memory for CPU-heavy processing with occasional GPU access" << std::endl;
    
    // Cleanup
    for (auto buf : buffers) {
        if (buf) zeMemFree(context, buf);
    }
    check(zeEventPoolDestroy(eventPool), "zeEventPoolDestroy");
    check(zeCommandListDestroy(cmdList), "zeCommandListDestroy");
    check(zeCommandQueueDestroy(cmdQueue), "zeCommandQueueDestroy");
}
