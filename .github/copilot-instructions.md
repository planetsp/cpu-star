<!-- Use this file to provide workspace-specific custom instructions to Copilot. For more details, visit https://code.visualstudio.com/docs/copilot/copilot-customization#_use-a-githubcopilotinstructionsmd-file -->

# CPU-Star Project Instructions

This is a C++ project for real-time CPU visualization and task pinning on Linux systems.

## Project Structure
- **src/main.cpp**: Application entry point with GTK4 initialization
- **src/cpu_monitor.h/cpp**: CPU utilization monitoring using /proc/stat
- **src/cpu_visualizer.h/cpp**: GTK4 GUI components and real-time visualization
- **src/task_manager.h/cpp**: Process management and CPU affinity control

## Key Technologies
- **C++17**: Modern C++ standard
- **GTK4**: GUI framework for Linux desktop integration
- **CMake**: Build system configuration
- **Linux APIs**: /proc/stat for CPU monitoring, sched_setaffinity for CPU pinning

## Coding Guidelines
- Use RAII principles for resource management
- Follow modern C++ best practices (smart pointers, const correctness)
- Keep system-specific code well-documented
- Use clear variable names that reflect CPU/system concepts
- Handle errors gracefully, especially for system calls

## System Integration
- Monitor CPU utilization via /proc/stat parsing
- Use sched_setaffinity() for CPU core pinning
- Implement real-time updates with GTK timers
- Color-code visualization: green (<70%), orange (70-90%), red (>90%)

## Build Requirements
- Linux system with GTK4 development libraries
- CMake 3.16+
- GCC/Clang with C++17 support
- pthread library for threading support
