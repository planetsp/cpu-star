#include "task_manager.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <dirent.h>
#include <unistd.h>
#include <sched.h>
#include <sys/types.h>
#include <chrono>
#include <algorithm>
#include <cstring>

TaskManager::TaskManager() : stress_test_running_(false) {
    // Constructor
}

TaskManager::~TaskManager() {
    stopStressTest();
}

std::vector<ProcessInfo> TaskManager::getRunningProcesses() {
    std::vector<ProcessInfo> processes;
    
    DIR* proc_dir = opendir("/proc");
    if (!proc_dir) {
        std::cerr << "Error: Cannot open /proc directory" << std::endl;
        return processes;
    }
    
    struct dirent* entry;
    while ((entry = readdir(proc_dir)) != nullptr) {
        // Check if directory name is a number (PID)
        if (strspn(entry->d_name, "0123456789") == strlen(entry->d_name)) {
            int pid = std::atoi(entry->d_name);
            
            // Read process name from /proc/[pid]/comm
            std::string comm_path = "/proc/" + std::string(entry->d_name) + "/comm";
            std::ifstream comm_file(comm_path);
            if (comm_file.is_open()) {
                ProcessInfo proc;
                proc.pid = pid;
                std::getline(comm_file, proc.name);
                
                // Remove newline if present
                if (!proc.name.empty() && proc.name.back() == '\n') {
                    proc.name.pop_back();
                }
                
                // Get current CPU affinity
                cpu_set_t mask;
                if (sched_getaffinity(pid, sizeof(mask), &mask) == 0) {
                    proc.cpu_affinity_mask = 0;
                    for (int i = 0; i < CPU_SETSIZE; ++i) {
                        if (CPU_ISSET(i, &mask)) {
                            proc.cpu_affinity_mask |= (1 << i);
                        }
                    }
                } else {
                    proc.cpu_affinity_mask = -1; // Error getting affinity
                }
                
                processes.push_back(proc);
            }
        }
    }
    
    closedir(proc_dir);
    
    // Sort by PID
    std::sort(processes.begin(), processes.end(), 
              [](const ProcessInfo& a, const ProcessInfo& b) {
                  return a.pid < b.pid;
              });
    
    return processes;
}

bool TaskManager::pinProcessToCPU(int pid, int cpu_core) {
    cpu_set_t mask;
    CPU_ZERO(&mask);
    CPU_SET(cpu_core, &mask);
    
    if (sched_setaffinity(pid, sizeof(mask), &mask) == 0) {
        std::cout << "Successfully pinned process " << pid << " to CPU " << cpu_core << std::endl;
        return true;
    } else {
        std::cerr << "Error: Failed to pin process " << pid << " to CPU " << cpu_core << std::endl;
        return false;
    }
}

bool TaskManager::unpinProcess(int pid) {
    cpu_set_t mask;
    CPU_ZERO(&mask);
    
    // Set affinity to all available CPUs
    int num_cpus = sysconf(_SC_NPROCESSORS_ONLN);
    for (int i = 0; i < num_cpus; ++i) {
        CPU_SET(i, &mask);
    }
    
    if (sched_setaffinity(pid, sizeof(mask), &mask) == 0) {
        std::cout << "Successfully unpinned process " << pid << std::endl;
        return true;
    } else {
        std::cerr << "Error: Failed to unpin process " << pid << std::endl;
        return false;
    }
}

void TaskManager::startStressTest(int duration_seconds) {
    if (stress_test_running_) {
        std::cout << "Stress test is already running" << std::endl;
        return;
    }
    
    std::cout << "Starting stress test for " << duration_seconds << " seconds..." << std::endl;
    stress_test_running_ = true;
    
    // Get number of CPU cores
    int num_cpus = sysconf(_SC_NPROCESSORS_ONLN);
    
    // Create stress threads for each CPU core
    for (int i = 0; i < num_cpus; ++i) {
        stress_threads_.emplace_back([this, i, duration_seconds]() {
            stressTestWorker(i);
            
            // Sleep for duration, checking periodically if we should stop
            auto start_time = std::chrono::steady_clock::now();
            while (stress_test_running_) {
                auto elapsed = std::chrono::steady_clock::now() - start_time;
                if (std::chrono::duration_cast<std::chrono::seconds>(elapsed).count() >= duration_seconds) {
                    break;
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
            }
        });
    }
}

void TaskManager::stopStressTest() {
    if (!stress_test_running_) {
        return;
    }
    
    std::cout << "Stopping stress test..." << std::endl;
    stress_test_running_ = false;
    
    // Wait for all threads to finish
    for (auto& thread : stress_threads_) {
        if (thread.joinable()) {
            thread.join();
        }
    }
    
    stress_threads_.clear();
    std::cout << "Stress test stopped" << std::endl;
}

void TaskManager::stressTestWorker(int core_id) {
    // Pin this thread to the specified CPU core
    cpu_set_t mask;
    CPU_ZERO(&mask);
    CPU_SET(core_id, &mask);
    pthread_setaffinity_np(pthread_self(), sizeof(mask), &mask);
    
    std::cout << "Stress test worker started on CPU " << core_id << std::endl;
    
    // Burn CPU cycles
    while (stress_test_running_) {
        burnCPU();
        // Small yield to prevent complete system lockup
        std::this_thread::yield();
    }
    
    std::cout << "Stress test worker stopped on CPU " << core_id << std::endl;
}

void TaskManager::burnCPU() {
    // Simple CPU-intensive calculation
    volatile double result = 0.0;
    for (int i = 0; i < 100000; ++i) {
        result += i * 3.14159 / (i + 1);
    }
}

void TaskManager::showPinTaskDialog() {
    // For now, just print some example processes
    // In a full implementation, this would show a GTK dialog
    
    std::cout << "\n=== Available Processes ===" << std::endl;
    auto processes = getRunningProcesses();
    
    // Show first 20 processes as an example
    int count = 0;
    for (const auto& proc : processes) {
        if (count++ >= 20) break;
        
        std::cout << "PID: " << proc.pid 
                  << ", Name: " << proc.name 
                  << ", CPU Mask: 0x" << std::hex << proc.cpu_affinity_mask << std::dec
                  << std::endl;
    }
    
    std::cout << "\nTo pin a process manually, use: taskset -cp <cpu_core> <pid>" << std::endl;
    std::cout << "Example: taskset -cp 0 " << getpid() << " (pins this program to CPU 0)" << std::endl;
}
