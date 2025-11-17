# Makefile for OneAPI Level Zero Application
# Advanced optimization and memory safety flags enabled

# all = build project
# clean = remove build artifacts
# rebuild = clean and build
# run = build and execute the application
# debug = build with debug symbols

# Compiler and flags
CXX := g++
TARGET := OneAPI_main.exe

# Level Zero SDK paths
LEVELZERO_INCLUDE := C:/Program Files/LevelZeroSDK/1.24.0/include/level_zero
LEVELZERO_LIB := C:/Program Files/LevelZeroSDK/1.24.0/lib

# Source files
SOURCES := OneAPI_main.cpp core/l0_core.cpp core/l0_sysman.cpp \
           features/memory_advisor.cpp features/slo_orchestrator.cpp

# Optimization flags
OPT_FLAGS := -O3 -march=native -mtune=native -flto -ffast-math \
             -funroll-loops -fomit-frame-pointer -finline-functions \
             -fprefetch-loop-arrays -ftree-vectorize

# Warning flags (memory safety and important warnings)
WARN_FLAGS := -Wall -Wextra -Wpedantic -Wshadow -Wformat=2 \
              -Wunused -Wcast-align -Wconversion -Wsign-conversion \
              -Wmissing-declarations -Wredundant-decls \
              -Wstrict-overflow=5 -Wwrite-strings -Wpointer-arith \
              -Wcast-qual -Wswitch-default -Wswitch-enum \
              -Wunreachable-code -Wfloat-equal \
              -Wstack-protector -fstack-protector-strong

# Memory safety flags
MEMORY_FLAGS := -D_FORTIFY_SOURCE=2 -fstack-protector-strong \
                -fstack-clash-protection -fcf-protection

# OpenMP flag
OPENMP_FLAG := -fopenmp

# Include and library paths
INCLUDES := -I"$(LEVELZERO_INCLUDE)"
LIBS := -L"$(LEVELZERO_LIB)" -lze_loader

# Complete compilation flags
CXXFLAGS := -std=c++17 $(OPT_FLAGS) $(WARN_FLAGS) $(MEMORY_FLAGS) $(OPENMP_FLAG) $(INCLUDES)
LDFLAGS := $(LIBS) $(OPENMP_FLAG)

# Phony targets
.PHONY: all clean rebuild run debug

# Default target
all: $(TARGET)
	@echo "Build complete!"

# Build target (compile directly to executable without .o files)
$(TARGET): $(SOURCES)
	@echo "Compiling and linking $(TARGET)..."
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET) $(LDFLAGS)

# Clean build artifacts
clean:
	@echo "Cleaning build artifacts..."
	@del /Q $(TARGET) 2>nul || echo.
	@echo "Clean complete!"

# Rebuild everything
rebuild: clean all

# Run the application
run: $(TARGET)
	@echo "Running $(TARGET)..."
	@./$(TARGET)

# Build with debug symbols (for development)
debug: CXXFLAGS := -std=c++17 -g -O0 $(WARN_FLAGS) $(MEMORY_FLAGS) $(OPENMP_FLAG) $(INCLUDES)
debug: clean $(TARGET)
	@echo "Debug build complete!"