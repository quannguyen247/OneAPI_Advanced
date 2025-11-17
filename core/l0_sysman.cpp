#include "l0_sysman.h"
#include "utils.h"
#include <iostream>
#include <vector>

SysmanManager::SysmanManager(L0Manager& manager) : l0_manager(manager) {
    // The sysman handle is the same as the device handle
    sysman_device_handle = static_cast<zes_device_handle_t>(l0_manager.getDevice());
}

SysmanManager::~SysmanManager() {
    // Handles are managed by L0, no explicit destruction needed for sysman handle
}

void SysmanManager::init() {
    if (!l0_manager.getDevice()) {
        std::cerr << "SysmanManager Error: L0Manager must be initialized first." << std::endl;
        return;
    }
    uint32_t count = 1;
    zesDeviceGet(l0_manager.getDriver(), &count, &sysman_device_handle);
    std::cout << "Sysman Initialized." << std::endl;
    initialized = true;
}

void SysmanManager::printPower() {
    if (!initialized) return;
    std::cout << "\n[Sysman] Reading Power Information..." << std::endl;
    
    uint32_t count = 0;
    zesDeviceEnumPowerDomains(sysman_device_handle, &count, nullptr);
    if (count == 0) {
        std::cout << "  No power domains found." << std::endl;
        return;
    }
    
    std::vector<zes_pwr_handle_t> powerHandles(count);
    zesDeviceEnumPowerDomains(sysman_device_handle, &count, powerHandles.data());
    
    for (uint32_t i = 0; i < count; ++i) {
        zes_power_properties_t props = {};
        props.stype = ZES_STRUCTURE_TYPE_POWER_PROPERTIES;
        zesPowerGetProperties(powerHandles[i], &props);
        
        zes_power_energy_counter_t energyCounter = {};
        zesPowerGetEnergyCounter(powerHandles[i], &energyCounter);
        
        std::cout << "  Power Domain " << i << ":" << std::endl;
        std::cout << "    Can Control: " << (props.canControl ? "Yes" : "No") << std::endl;
        std::cout << "    Energy (uJ): " << energyCounter.energy << std::endl;
        std::cout << "    Timestamp: " << energyCounter.timestamp << std::endl;
        
        if (props.canControl) {
            zes_power_sustained_limit_t sustained = {};
            zes_power_burst_limit_t burst = {};
            zes_power_peak_limit_t peak = {};
            
            if (ZE_RESULT_SUCCESS == zesPowerGetLimits(powerHandles[i], &sustained, &burst, &peak)) {
                std::cout << "    Sustained Power Limit: " << sustained.power / 1000.0 << "W" << std::endl;
            }
        }
    }
}

void SysmanManager::printTemperature() {
    if (!initialized) return;
    std::cout << "\n[Sysman] Reading Temperature Information..." << std::endl;
    
    uint32_t count = 0;
    zesDeviceEnumTemperatureSensors(sysman_device_handle, &count, nullptr);
    if (count == 0) {
        std::cout << "  No temperature sensors found." << std::endl;
        return;
    }
    
    std::vector<zes_temp_handle_t> tempHandles(count);
    zesDeviceEnumTemperatureSensors(sysman_device_handle, &count, tempHandles.data());
    
    for (uint32_t i = 0; i < count; ++i) {
        zes_temp_properties_t props = {};
        props.stype = ZES_STRUCTURE_TYPE_TEMP_PROPERTIES;
        zesTemperatureGetProperties(tempHandles[i], &props);
        
        double temperature = 0.0;
        if (ZE_RESULT_SUCCESS == zesTemperatureGetState(tempHandles[i], &temperature)) {
            std::cout << "  Sensor " << i << " (Type: ";
            switch(props.type) {
                case ZES_TEMP_SENSORS_GLOBAL: std::cout << "Global"; break;
                case ZES_TEMP_SENSORS_GPU: std::cout << "GPU"; break;
                case ZES_TEMP_SENSORS_MEMORY: std::cout << "Memory"; break;
                case ZES_TEMP_SENSORS_GLOBAL_MIN:
                case ZES_TEMP_SENSORS_GPU_MIN:
                case ZES_TEMP_SENSORS_MEMORY_MIN:
                case ZES_TEMP_SENSORS_GPU_BOARD:
                case ZES_TEMP_SENSORS_GPU_BOARD_MIN:
                case ZES_TEMP_SENSORS_VOLTAGE_REGULATOR:
                case ZES_TEMP_SENSORS_FORCE_UINT32:
                default: std::cout << "Other"; break;
            }
            std::cout << "): " << temperature << "°C" << std::endl;
        }
    }
}

void SysmanManager::printFrequency() {
    if (!initialized) return;
    std::cout << "\n[Sysman] Reading Frequency Information..." << std::endl;
    
    uint32_t count = 0;
    zesDeviceEnumFrequencyDomains(sysman_device_handle, &count, nullptr);
    if (count == 0) {
        std::cout << "  No frequency domains found." << std::endl;
        return;
    }
    
    std::vector<zes_freq_handle_t> freqHandles(count);
    zesDeviceEnumFrequencyDomains(sysman_device_handle, &count, freqHandles.data());
    
    for (uint32_t i = 0; i < count; ++i) {
        zes_freq_properties_t props = {};
        props.stype = ZES_STRUCTURE_TYPE_FREQ_PROPERTIES;
        zesFrequencyGetProperties(freqHandles[i], &props);
        
        zes_freq_state_t state = {};
        if (ZE_RESULT_SUCCESS == zesFrequencyGetState(freqHandles[i], &state)) {
            std::cout << "  Frequency Domain " << i << ":" << std::endl;
            std::cout << "    Current: " << state.actual << " MHz" << std::endl;
            std::cout << "    Requested: " << state.request << " MHz" << std::endl;
            std::cout << "    Throttle Reasons: 0x" << std::hex << state.throttleReasons << std::dec << std::endl;
            std::cout << "    Min: " << props.min << " MHz, Max: " << props.max << " MHz" << std::endl;
            std::cout << "    Can Control: " << (props.canControl ? "Yes" : "No") << std::endl;
        }
    }
}

void SysmanManager::printRasErrors() {
    if (!initialized) return;
    std::cout << "\n[Sysman] Reading RAS Error Information..." << std::endl;
    
    uint32_t count = 0;
    zesDeviceEnumRasErrorSets(sysman_device_handle, &count, nullptr);
    if (count == 0) {
        std::cout << "  No RAS error sets found." << std::endl;
        return;
    }
    
    std::vector<zes_ras_handle_t> rasHandles(count);
    zesDeviceEnumRasErrorSets(sysman_device_handle, &count, rasHandles.data());
    
    for (uint32_t i = 0; i < count; ++i) {
        zes_ras_properties_t props = {};
        props.stype = ZES_STRUCTURE_TYPE_RAS_PROPERTIES;
        zesRasGetProperties(rasHandles[i], &props);
        
        zes_ras_state_t state = {};
        if (ZE_RESULT_SUCCESS == zesRasGetState(rasHandles[i], 0, &state)) {
            std::cout << "  RAS Error Set " << i << " (Type: ";
            switch(props.type) {
                case ZES_RAS_ERROR_TYPE_CORRECTABLE: std::cout << "Correctable"; break;
                case ZES_RAS_ERROR_TYPE_UNCORRECTABLE: std::cout << "Uncorrectable"; break;
                case ZES_RAS_ERROR_TYPE_FORCE_UINT32:
                default: std::cout << "Unknown"; break;
            }
            std::cout << "):" << std::endl;
            
            uint64_t totalErrors = 0;
            for (int j = 0; j < ZES_MAX_RAS_ERROR_CATEGORY_COUNT; ++j) {
                totalErrors += state.category[j];
            }
            std::cout << "    Total Errors: " << totalErrors << std::endl;
        }
    }
}

void SysmanManager::setPowerLimit(double limit) {
    if (!initialized) return;
    std::cout << "\n[Sysman] Setting Power Limit to " << limit << "W..." << std::endl;
    
    uint32_t count = 0;
    zesDeviceEnumPowerDomains(sysman_device_handle, &count, nullptr);
    if (count == 0) {
        std::cout << "  No power domains found." << std::endl;
        return;
    }
    
    std::vector<zes_pwr_handle_t> powerHandles(count);
    zesDeviceEnumPowerDomains(sysman_device_handle, &count, powerHandles.data());
    
    for (uint32_t i = 0; i < count; ++i) {
        zes_power_properties_t props = {};
        props.stype = ZES_STRUCTURE_TYPE_POWER_PROPERTIES;
        zesPowerGetProperties(powerHandles[i], &props);
        
        if (props.canControl) {
            zes_power_sustained_limit_t sustained = {};
            sustained.enabled = true;
            sustained.power = static_cast<int32_t>(limit * 1000); // Convert W to mW
            sustained.interval = 0; // Use default
            
            if (ZE_RESULT_SUCCESS == zesPowerSetLimits(powerHandles[i], &sustained, nullptr, nullptr)) {
                std::cout << "  Successfully set power limit on domain " << i << std::endl;
            } else {
                std::cout << "  Failed to set power limit on domain " << i << std::endl;
            }
        } else {
            std::cout << "  Domain " << i << " does not support power control." << std::endl;
        }
    }
}

void SysmanManager::setFrequencyRange(double min_freq, double max_freq) {
    if (!initialized) return;
    std::cout << "\n[Sysman] Setting Frequency Range to " << min_freq << "-" << max_freq << "MHz..." << std::endl;
    
    uint32_t count = 0;
    zesDeviceEnumFrequencyDomains(sysman_device_handle, &count, nullptr);
    if (count == 0) {
        std::cout << "  No frequency domains found." << std::endl;
        return;
    }
    
    std::vector<zes_freq_handle_t> freqHandles(count);
    zesDeviceEnumFrequencyDomains(sysman_device_handle, &count, freqHandles.data());
    
    for (uint32_t i = 0; i < count; ++i) {
        zes_freq_properties_t props = {};
        props.stype = ZES_STRUCTURE_TYPE_FREQ_PROPERTIES;
        zesFrequencyGetProperties(freqHandles[i], &props);
        
        if (props.canControl) {
            zes_freq_range_t range = {};
            range.min = min_freq;
            range.max = max_freq;
            
            if (ZE_RESULT_SUCCESS == zesFrequencySetRange(freqHandles[i], &range)) {
                std::cout << "  Successfully set frequency range on domain " << i << std::endl;
            } else {
                std::cout << "  Failed to set frequency range on domain " << i << std::endl;
            }
        } else {
            std::cout << "  Domain " << i << " does not support frequency control." << std::endl;
        }
    }
}

bool SysmanManager::hasPowerDomains() {
    if (!initialized) return false;
    
    uint32_t count = 0;
    zesDeviceEnumPowerDomains(sysman_device_handle, &count, nullptr);
    return count > 0;
}
