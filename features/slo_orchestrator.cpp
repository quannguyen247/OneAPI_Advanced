#include "slo_orchestrator.h"
#include <iostream>
#include <thread>
#include <chrono>

SloOrchestrator::SloOrchestrator(L0Manager& l0, SysmanManager& sysman) 
    : l0_manager(l0), sysman_manager(sysman) {}

double SloOrchestrator::runMockInference() {
    // This is a placeholder. In a real scenario, this would execute a real
    // inference kernel on the GPU. We simulate it with a sleep.
    std::this_thread::sleep_for(std::chrono::milliseconds(45));
    // Return a simulated latency
    return 45.0 + (rand() % 10) - 5; // 45ms +/- 5ms
}

void SloOrchestrator::run(double target_latency_ms) {
    std::cout << "\n--- Running SLO Orchestrator ---" << std::endl;
    std::cout << "Target P95 Latency: " << target_latency_ms << " ms" << std::endl;

    int batch_size = 4;
    int stall_counter = 0;  // Counter for when we can't make progress
    const int MAX_STALL_ITERATIONS = 5;  // Exit after 5 stalled iterations

    // Check if power control is available
    bool power_control_available = sysman_manager.hasPowerDomains();
    if (!power_control_available) {
        std::cout << "\n[WARNING] Power control not available on this GPU." << std::endl;
        std::cout << "SLO Orchestrator will only adjust batch size." << std::endl;
        std::cout << "This may be an iGPU or requires administrator privileges.\n" << std::endl;
    }

    for (int iteration = 0; iteration < 20; ++iteration) {  // Limit to 20 iterations
        if (iteration % 3 == 0) {  // Print power/temp every 3 iterations to reduce spam
            sysman_manager.printPower();
            sysman_manager.printTemperature();
        }

        double current_latency = runMockInference();
        std::cout << "\n[Iteration " << (iteration + 1) << "] Current Latency: " << current_latency 
                  << "ms | Batch Size: " << batch_size << std::endl;

        if (current_latency > target_latency_ms) {
            // Latency is too high, need to reduce load
            if (batch_size > 1) {
                batch_size--;
                std::cout << "Action: Reducing batch size to " << batch_size << std::endl;
                stall_counter = 0;  // Reset counter if we made a change
            } else {
                std::cout << "Action: Batch size already at minimum (1). Cannot reduce further." << std::endl;
                stall_counter++;
                
                if (power_control_available) {
                    std::cout << "Attempting to reduce power limit..." << std::endl;
                    sysman_manager.setPowerLimit(15.0);
                }
            }
        } else {
            // We have headroom
            std::cout << "Action: Latency is within target. Increasing batch size to " << (batch_size + 1) << std::endl;
            batch_size++;
            stall_counter = 0;  // Reset counter
            
            if (power_control_available) {
                sysman_manager.setPowerLimit(30.0);
            }
        }

        // Exit if we're stalled (can't improve latency)
        if (stall_counter >= MAX_STALL_ITERATIONS) {
            std::cout << "\n[INFO] Cannot meet target latency with current configuration." << std::endl;
            std::cout << "Target: " << target_latency_ms << "ms, Actual: ~" << current_latency << "ms" << std::endl;
            std::cout << "Consider increasing target latency or optimizing inference workload." << std::endl;
            break;
        }

        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    
    std::cout << "\n[SLO Orchestrator] Completed." << std::endl;
}
