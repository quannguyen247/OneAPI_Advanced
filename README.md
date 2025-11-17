# OneAPI_iGPU

Advanced GPU Management and AI Inference Optimization using Intel OneAPI Level Zero.

## Overview

This project provides a comprehensive suite of tools for managing Intel GPUs using the Level Zero API, with a focus on AI/ML workload optimization and system management.

## Features

### Core Infrastructure
- **L0 Core Manager (`l0_core.h/cpp`)**: Low-level Level Zero resource management
  - Device discovery and initialization
  - Context and command queue management
  - Queue group detection and configuration

- **Sysman Manager (`l0_sysman.h/cpp`)**: System management and telemetry
  - Real-time power monitoring and control
  - Temperature sensor reading
  - Frequency monitoring and adjustment
  - RAS (Reliability, Availability, Serviceability) error tracking

### Advanced Features

#### 1. Memory Bandwidth Stress Test
- Measures GPU memory throughput using copy engines
- Auto-detects maximum allocatable memory
- Utilizes multiple copy engines for maximum bandwidth
- Real-time bandwidth reporting in GB/s

#### 2. USM Memory Advisor (Idea 7)
- Benchmarks three USM memory types:
  - Host memory
  - Device memory
  - Shared memory
- Provides performance comparison and recommendations
- Helps optimize tensor placement for AI workloads

#### 3. SLO Orchestrator (Idea 1)
- AI Inference latency management
- Dynamic power and frequency adjustment
- Batch size optimization
- Maintains P95 latency targets
- Real-time monitoring and control loop

#### 4. GPU System Information
- Comprehensive device properties
- Memory configuration and bandwidth
- Compute capabilities (EUs, slices, sub-slices)
- Hardware specifications

## Project Structure

```
OneAPI_Advanced/
├── LICENSE
├── Makefile
├── README.md
├── OneAPI_main.cpp              # Main application with interactive menu
├── core/                        # Core infrastructure
│   ├── l0_core.h/cpp           # Level Zero core management
│   ├── l0_sysman.h/cpp         # System management (Sysman API)
│   └── utils.h                 # Utility functions (error checking)
├── features/                    # Advanced features
│   ├── memory_advisor.h/cpp    # Memory performance analysis
│   └── slo_orchestrator.h/cpp  # SLO-based inference optimization
└── .vscode/                     # VS Code configuration
    ├── c_cpp_properties.json
    └── settings.json
```

## Build Instructions

### Prerequisites
- Intel GPU (integrated or Arc discrete)
- Intel Level Zero SDK (installed at `C:/Program Files/LevelZeroSDK/`)
- C++17 compatible compiler (g++, clang++, or MSVC)
- OpenMP support

### VS Code Setup (IntelliSense)
To enable IntelliSense for Level Zero API in VS Code, add the SDK include path to your workspace settings:

1. Open `.vscode/c_cpp_properties.json`
2. Add to `includePath`:
   ```json
   "C:/Program Files/LevelZeroSDK/1.24.0/include/level_zero"
   ```
3. Restart VS Code to apply changes

### Compilation (Windows with g++)
```bash
g++ -O3 -std=c++17 -fopenmp ^
    OneAPI_main.cpp core/l0_core.cpp core/l0_sysman.cpp ^
    features/memory_advisor.cpp features/slo_orchestrator.cpp ^
    -o OneAPI_main.exe ^
    -I "C:/Program Files/LevelZeroSDK/1.24.0/include/level_zero" ^
    -L "C:/Program Files/LevelZeroSDK/1.24.0/lib" ^
    -lze_loader
```

### VS Code Build Task
The project includes a pre-configured build task. Press `Ctrl+Shift+B` to build.

## Usage

Run the application:
```bash
./OneAPI_main.exe
```

### Interactive Menu
```
========================================
===  OneAPI Level Zero Feature Menu ===
========================================
1. Run Memory Bandwidth Stress Test
2. Benchmark USM Memory Types (Host/Device/Shared)
3. Run SLO Orchestrator (AI Inference Latency Control)
4. Display GPU System Information
5. Display Power Information
6. Display Temperature Information
7. Display Frequency Information
8. Display RAS Error Information
9. Set Power Limit
10. Set Frequency Range
0. Exit
========================================
```

## Use Cases

### 1. GPU Performance Testing
- Measure maximum memory bandwidth
- Identify thermal throttling
- Verify power delivery

### 2. AI/ML Workload Optimization
- Choose optimal memory type for tensors
- Maintain inference latency SLOs
- Balance throughput vs power consumption

### 3. System Monitoring
- Track GPU health metrics
- Monitor RAS errors for reliability
- Observe power and thermal behavior

### 4. Power Management
- Set custom TDP limits
- Control frequency ranges
- Optimize for performance or efficiency

## Advanced Features Roadmap

The architecture supports expansion for these additional ideas:

- **Layer-wise GPU Tuner (Idea 2)**: Per-layer profiling for DL models
- **Multi-Tenant GPU Sharing (Idea 3)**: MIG-like partitioning
- **Video AI Pipeline (Idea 4)**: QuickSync + AI + NVENC integration
- **Cluster Autoscaler (Idea 5)**: K8s GPU-aware autoscaling
- **GPU Health Guard (Idea 6)**: RAS-aware training monitoring
- **Mixed-Precision Profiler (Idea 8)**: Energy-aware quantization

## Technical Details

### API Usage
- **Core API**: Device management, memory allocation, command queues
- **Sysman API**: Power, frequency, temperature, RAS monitoring
- **USM (Unified Shared Memory)**: Host, Device, and Shared allocations

### Performance Features
- Multiple command queues for parallelism
- Asynchronous execution
- Event-based timing
- Copy engine utilization

## License
See LICENSE file for details.

## Contributing
Contributions are welcome! This project demonstrates advanced Level Zero capabilities for GPU management and AI workload optimization.

## References
- [Intel Level Zero Specification](https://spec.oneapi.io/level-zero/latest/index.html)
- [oneAPI Programming Guide](https://www.intel.com/content/www/us/en/developer/tools/oneapi/programming-guide.html)

## Disclaimer

This tool is currently under development. Many features may still contain bugs, errors, or may not function as intended. We are actively working to improve and complete the functionality in future updates. Your feedback and contributions are welcome to help us enhance this project.