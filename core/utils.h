#pragma once
#include <iostream>
#include "../LevelZeroSDK/1.24.0/include/level_zero/ze_api.h"

// Helper function to check results, will be used throughout the codebase
inline void check(ze_result_t res, const char* func_name) {
    if (res != ZE_RESULT_SUCCESS) {
        std::cerr << "ERROR: " << func_name << " failed with code 0x" << std::hex << res << std::endl;
        exit(1);
    }
}
