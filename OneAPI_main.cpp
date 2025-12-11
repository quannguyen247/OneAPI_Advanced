#include <iostream>
#include <vector>
#include <thread>
#include <cstdlib>
#include "LevelZeroSDK/1.24.0/include/level_zero/ze_api.h"
#include "LevelZeroSDK/1.24.0/include/level_zero/zes_api.h"
#include "core/l0_core.h"
#include "core/l0_sysman.h"
#include "features/memory_advisor.h"
#include "features/slo_orchestrator.h"

// Forward declarations
void printMenu();
void displaySystemInfo(L0Manager& l0_manager);

void printMenu() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "===  OneAPI Level Zero Feature Menu ===" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "1. Run Memory Bandwidth Stress Test" << std::endl;
    std::cout << "2. Benchmark USM Memory Types (Host/Device/Shared)" << std::endl;
    std::cout << "3. Run SLO Orchestrator (AI Inference Latency Control)" << std::endl;
    std::cout << "4. Display GPU System Information" << std::endl;
    std::cout << "5. Display Power Information" << std::endl;
    std::cout << "6. Display Temperature Information" << std::endl;
    std::cout << "7. Display Frequency Information" << std::endl;
    std::cout << "8. Display RAS Error Information" << std::endl;
    std::cout << "9. Set Power Limit" << std::endl;
    std::cout << "10. Set Frequency Range" << std::endl;
    std::cout << "0. Exit" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "Enter your choice: ";
}

void displaySystemInfo(L0Manager& l0_manager) {
    std::cout << "\n=== GPU System Information ===" << std::endl;
    
    ze_device_handle_t device = l0_manager.getDevice();
    
    // Device Properties
    ze_device_properties_t deviceProps = {};
    deviceProps.stype = ZE_STRUCTURE_TYPE_DEVICE_PROPERTIES;
    zeDeviceGetProperties(device, &deviceProps);
    
    std::cout << "Device Name: " << deviceProps.name << std::endl;
    std::cout << "Device Type: " << (deviceProps.type == ZE_DEVICE_TYPE_GPU ? "GPU" : "Other") << std::endl;
    std::cout << "Vendor ID: 0x" << std::hex << deviceProps.vendorId << std::dec << std::endl;
    std::cout << "Device ID: 0x" << std::hex << deviceProps.deviceId << std::dec << std::endl;
    std::cout << "Max Clock Rate: " << deviceProps.coreClockRate << " MHz" << std::endl;
    
    // Memory Properties
    uint32_t memCount = 0;
    zeDeviceGetMemoryProperties(device, &memCount, nullptr);
    if (memCount > 0) {
        std::vector<ze_device_memory_properties_t> memProps(memCount);
        for (auto& prop : memProps) {
            prop.stype = ZE_STRUCTURE_TYPE_DEVICE_MEMORY_PROPERTIES;
        }
        zeDeviceGetMemoryProperties(device, &memCount, memProps.data());
        
        std::cout << "\nMemory Information:" << std::endl;
        for (uint32_t i = 0; i < memCount; ++i) {
            std::cout << "  Memory Module " << i << ":" << std::endl;
            std::cout << "    Total Size: " << memProps[i].totalSize / (1024*1024*1024) << " GB" << std::endl;
            std::cout << "    Max Clock Rate: " << memProps[i].maxClockRate << " MHz" << std::endl;
            std::cout << "    Max Bus Width: " << memProps[i].maxBusWidth << " bits" << std::endl;
        }
    }
    
    // Compute Properties
    ze_device_compute_properties_t computeProps = {};
    computeProps.stype = ZE_STRUCTURE_TYPE_DEVICE_COMPUTE_PROPERTIES;
    zeDeviceGetComputeProperties(device, &computeProps);
    
    std::cout << "\nCompute Properties:" << std::endl;
    std::cout << "  Max Total Group Size: " << computeProps.maxTotalGroupSize << std::endl;
    std::cout << "  Max Group Size X: " << computeProps.maxGroupSizeX << std::endl;
    std::cout << "  Max Group Size Y: " << computeProps.maxGroupSizeY << std::endl;
    std::cout << "  Max Group Size Z: " << computeProps.maxGroupSizeZ << std::endl;
    std::cout << "  Max Shared Local Memory: " << computeProps.maxSharedLocalMemory << " bytes" << std::endl;
    std::cout << "  Sub-group Sizes Supported: " << computeProps.numSubGroupSizes << std::endl;
}

int main() {
    std::cout << "Initializing OneAPI Level Zero..." << std::endl;
    
    // Initialize L0 Core
    L0Manager l0_manager;
    l0_manager.init();
    
    // Initialize Sysman
    SysmanManager sysman_manager(l0_manager);
    sysman_manager.init();
    
    // Create feature handlers
    MemoryAdvisor memory_advisor(l0_manager);
    SloOrchestrator slo_orchestrator(l0_manager, sysman_manager);
    
    int choice = -1;
    while (choice != 0) {
        printMenu();
        std::cin >> choice;
        
        // Clear input buffer
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        
        switch (choice) {
            case 1:
                std::cout << "\n=== Memory Bandwidth Stress Test ===" << std::endl;
                std::cout << "Note: This will run indefinitely. Press Ctrl+C to stop." << std::endl;
                std::cout << "Press Enter to continue...";
                std::cin.get();
                memory_advisor.runBandwidthStressTest();
                break;
                
            case 2:
                memory_advisor.benchmarkUsmTypes();
                break;
                
            case 3: {
                std::cout << "\n=== SLO Orchestrator ===" << std::endl;
                std::cout << "Enter target P95 latency in milliseconds (e.g., 50): ";
                double target_latency;
                std::cin >> target_latency;
                std::cout << "Note: This will run indefinitely. Press Ctrl+C to stop." << std::endl;
                std::cout << "Press Enter to continue...";
                std::cin.ignore();
                std::cin.get();
                slo_orchestrator.run(target_latency);
                break;
            }
                
            case 4:
                displaySystemInfo(l0_manager);
                break;
                
            case 5:
                sysman_manager.printPower();
                break;
                
            case 6:
                sysman_manager.printTemperature();
                break;
                
            case 7:
                sysman_manager.printFrequency();
                break;
                
            case 8:
                sysman_manager.printRasErrors();
                break;
                
            case 9: {
                std::cout << "\nEnter power limit in Watts (e.g., 75): ";
                double power_limit;
                std::cin >> power_limit;
                sysman_manager.setPowerLimit(power_limit);
                break;
            }
                
            case 10: {
                std::cout << "\nEnter minimum frequency in MHz (e.g., 300): ";
                double min_freq;
                std::cin >> min_freq;
                std::cout << "Enter maximum frequency in MHz (e.g., 1500): ";
                double max_freq;
                std::cin >> max_freq;
                sysman_manager.setFrequencyRange(min_freq, max_freq);
                break;
            }
                
            case 0:
                std::cout << "\nExiting OneAPI Level Zero application. Goodbye!" << std::endl;
                break;
                
            default:
                std::cout << "\nInvalid choice. Please try again." << std::endl;
                break;
        }
        
        if (choice != 0 && choice != 1 && choice != 3) {
            std::cout << "\nPress Enter to continue...";
            std::cin.get();
        }
    }
    
    return 0;
} 