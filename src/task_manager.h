#pragma once

#include <vector>
#include <string>
#include <thread>

struct ProcessInfo {
    int pid;
    std::string name;
    int cpu_affinity_mask;
};

class TaskManager {
public:
    TaskManager();
    ~TaskManager();
    
    // Process management
    std::vector<ProcessInfo> getRunningProcesses();
    bool pinProcessToCPU(int pid, int cpu_core);
    bool unpinProcess(int pid);
    
    // Stress testing
    void startStressTest(int duration_seconds = 30);
    void stopStressTest();
    bool isStressTestRunning() const { return stress_test_running_; }
    
    // UI helpers
    void showPinTaskDialog();
    
private:
    bool stress_test_running_;
    std::vector<std::thread> stress_threads_;
    
    void stressTestWorker(int core_id);
    void burnCPU();
};
